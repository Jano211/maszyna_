#include "stdafx.h"
#include "doctest.h"

#include "catenary_catalog_text.h"
#include "world/catenary_cantilever.h"
#include "world/catenary_disconnector_set.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <numbers>
#include <string>
#include <string_view>
#include <vector>

// the supports and the drive of a disconnector on a mast ("disconnector_mounting", "disconnector_drive" of traction_supports.txt): what
// holds them follows the channel section and the thickness of the mast, which tapers

namespace {

using test::parsed;

std::string_view constexpr kCatalog{
    "pole Phooks top 8 length 8 depth 0.2 0.4 width 0.12 disconnector hooks endpole "
    "pole Prods top 8 length 8 depth 0.2 0.3 width 0.16 disconnector rods endpole "
    "pole Pbare top 8 length 8 depth 0.2 0.3 width 0.16 endpole "
    "disconnector_mounting bracket front br back brt skin t/odl row 0.09 row -0.09 seat 0.25 0.05 enddisconnector_mounting "
    "disconnector_mounting guide front gd back gdt skin t/odl row 0.03 enddisconnector_mounting "
    "disconnector_mounting hand front hd back hdt skin t/odl row 0.03 seat 0.17 0 shift -0.04 enddisconnector_mounting "
    "disconnector_mounting motor front mt back mtt skin t/odl row 0.03 seat 0.28 0 enddisconnector_mounting "
    "disconnector_mounting screws skin t/odl hooks 0.12 h120 hooks 0.16 h160 clamp cl nut nt rod 0.3 r300 rod 0.19 r190 enddisconnector_mounting "
    "disconnector_drive 7460 body box lever lev pivot 0.05 -0.12 0.17 angles -30 30 rod 0.04 0 0.41 foot 0.03 foot 0.25 enddisconnector_drive "
    "disconnector_drive 7470 body mbox rod -0.04 0 0.35 foot 0.05 motor enddisconnector_drive "};

std::vector<catenary::disconnector_piece> pieces(catenary::disconnector_set const &set, std::string_view const part) {
	std::vector<catenary::disconnector_piece> found;
	std::ranges::copy_if(set.pieces, std::back_inserter(found), [part](catenary::disconnector_piece const &piece) { return piece.part == part; });
	return found;
}

} // namespace

TEST_CASE("disconnector set: hooks behind a mast of channels, clamps on its side") {
	std::vector<std::string> errors;
	auto const catalog{parsed(kCatalog, errors)};
	REQUIRE(errors.empty());
	auto const &pole{*catalog.pole("Phooks")};
	auto const behind{catenary::assemble_disconnector(catalog, {.pole = pole, .parallel = true, .height = 7.05, .drive_height = 1.2})};
	REQUIRE(behind.has_value());
	// the bracket at 7.0 m, where the mast is 0.225 m thick
	CHECK(behind->seat == doctest::Approx(0.1125 + 0.25));
	CHECK(pieces(*behind, "h120").size() == 5);
	CHECK(pieces(*behind, "cl").empty());
	CHECK(pieces(*behind, "brt").empty());
	CHECK(pieces(*behind, "hd").size() == 2);
	auto const beside{catenary::assemble_disconnector(catalog, {.pole = pole, .height = 7.05, .drive_height = 1.2})};
	REQUIRE(beside.has_value());
	CHECK(beside->seat == doctest::Approx(0.06 + 0.25));
	auto const clamps{pieces(*beside, "cl")};
	REQUIRE(clamps.size() == 10);
	// inside the flange of 55 mm of each channel, further apart lower down
	CHECK(std::abs(clamps.front().at[1]) == doctest::Approx(0.5 * pole.depth(7.0) - 0.055 - 0.012));
	CHECK(std::abs(clamps.back().at[1]) > std::abs(clamps.front().at[1]));
}

TEST_CASE("disconnector set: rods round the mast, the shortest long enough") {
	std::vector<std::string> errors;
	auto const catalog{parsed(kCatalog, errors)};
	auto const &pole{*catalog.pole("Prods")};
	auto const beside{catenary::assemble_disconnector(catalog, {.pole = pole, .height = 7.05, .drive_height = 1.2})};
	REQUIRE(beside.has_value());
	CHECK(pieces(*beside, "r190").size() == 10);
	CHECK(pieces(*beside, "nt").size() == 10);
	REQUIRE(pieces(*beside, "brt").size() == 1);
	CHECK(pieces(*beside, "brt").front().at[0] == doctest::Approx(-0.08));
	auto const behind{catenary::assemble_disconnector(catalog, {.pole = pole, .parallel = true, .height = 7.05, .drive_height = 1.2})};
	REQUIRE(behind.has_value());
	CHECK(pieces(*behind, "r190").empty());
	CHECK(pieces(*behind, "r300").size() >= 6);
}

TEST_CASE("disconnector set: the lever goes with the state, the box chosen or the usual one") {
	std::vector<std::string> errors;
	auto const catalog{parsed(kCatalog, errors)};
	auto const &pole{*catalog.pole("Prods")};
	auto const lever = [&catalog, &pole](double const shown) {
		auto const set{catenary::assemble_disconnector(catalog, {.pole = pole, .height = 7.05, .drive_height = 1.2, .shown = shown})};
		return pieces(*set, "lev").front().angle;
	};
	CHECK(lever(0.0) == doctest::Approx(-30.0));
	CHECK(lever(0.5) == doctest::Approx(0.0));
	CHECK(lever(1.0) == doctest::Approx(30.0));
	auto const motor{catenary::assemble_disconnector(catalog, {.pole = pole, .motor = true, .height = 7.05, .drive_height = 1.2})};
	REQUIRE(motor.has_value());
	CHECK(pieces(*motor, "mbox").size() == 1);
	CHECK(pieces(*motor, "mt").size() == 1);
	CHECK(pieces(*motor, "lev").empty());
	CHECK(motor->rod[2] == doctest::Approx(1.2));
	auto const chosen{catenary::assemble_disconnector(catalog, {.pole = pole, .motor = true, .height = 7.05, .drive_height = 1.2, .drive = "7460"})};
	CHECK(pieces(*chosen, "box").size() == 1);
}

TEST_CASE("disconnector set: none on a mast without its word or without the entries") {
	std::vector<std::string> errors;
	auto const catalog{parsed(kCatalog, errors)};
	CHECK_FALSE(catenary::assemble_disconnector(catalog, {.pole = *catalog.pole("Pbare"), .height = 7.05, .drive_height = 1.2}).has_value());
	auto const bare{parsed("pole P top 8 length 8 depth 0.2 0.3 width 0.16 disconnector rods endpole", errors)};
	CHECK(errors.empty());
	CHECK_FALSE(catenary::assemble_disconnector(bare, {.pole = *bare.pole("P"), .height = 7.05, .drive_height = 1.2}).has_value());
}

TEST_CASE("disconnector set: supports of its own where the mast fits them, otherwise the usual ones") {
	std::vector<std::string> errors;
	auto const catalog{parsed(std::string{kCatalog} +
	                              "pole Pwide top 8 length 8 depth 0.2 0.4 width 0.16 disconnector hooks endpole "
	                              "disconnector_mounting old front f120 back b120 mirror m120 mirror_back mb120 channel 0.12 thick 0.25 seat 0.3 0.1 enddisconnector_mounting "
	                              "disconnector_mounting old front f160 channel 0.16 thick 0.35 seat 0.3 0.1 enddisconnector_mounting "
	                              "disconnector_mounting side front s120 channel 0.12 seat 0.2 0 enddisconnector_mounting "
	                              "disconnector_drive oldbox body obox rod 0.1 0 0.4 foot 0.05 beside side enddisconnector_drive "
	                              "disconnector_unit old base b cradle c insulator i behind old guide_behind none enddisconnector_unit",
	                          errors)};
	REQUIRE(errors.empty());
	auto const *unit{catalog.disconnector_unit("old")};
	REQUIRE(unit != nullptr);
	auto const behind = [&catalog, unit](std::string_view const pole, bool const other) {
		return *catenary::assemble_disconnector(catalog, {.pole = *catalog.pole(std::string{pole}), .parallel = true, .height = 7.05, .drive_height = 1.2, .drive = "oldbox", .unit = unit, .other_side = other});
	};
	auto const usual{behind("Phooks", false)};
	REQUIRE(pieces(usual, "m120").size() == 1);
	// its own bolts are in the model
	CHECK(pieces(usual, "h120").size() == 1);
	CHECK(pieces(usual, "br").empty());
	CHECK(pieces(usual, "gd").empty());
	CHECK(usual.seat == doctest::Approx(0.5 * catalog.pole("Phooks")->depth(6.95) + 0.3));
	REQUIRE(pieces(usual, "mb120").size() == 1);
	CHECK(pieces(usual, "mb120").front().at[0] == doctest::Approx(-0.5 * catalog.pole("Phooks")->depth(6.95)));
	auto const other{behind("Phooks", true)};
	CHECK(pieces(other, "f120").size() == 1);
	CHECK(pieces(other, "b120").size() == 1);
	// the one for the wider channel is for a mast far deeper
	CHECK(pieces(behind("Pwide", false), "br").size() == 1);
	auto const beside{catenary::assemble_disconnector(catalog, {.pole = *catalog.pole("Phooks"), .height = 7.05, .drive_height = 1.2, .drive = "oldbox", .unit = unit})};
	REQUIRE(beside.has_value());
	CHECK(pieces(*beside, "br").size() == 1);
	CHECK(pieces(*beside, "s120").size() == 1);
	CHECK(beside->rod[0] == doctest::Approx(0.06 + 0.2 + 0.1));
}

TEST_CASE("disconnector set: a mast of a gantry holds the supports turned by a quarter") {
	std::vector<std::string> errors;
	auto const catalog{parsed(std::string{kCatalog} + "mast Mleg model m width 0.4 length 0.16 height 8 mount 7 7 disconnector hooks endmast", errors)};
	REQUIRE(errors.empty());
	auto const *mast{catalog.mast("Mleg")};
	REQUIRE(mast != nullptr);
	auto const pole{catenary::pole_of_mast(*mast)};
	// across the track: on the web of a channel, half of the spacing away
	auto const behind{catenary::assemble_disconnector(catalog, {.pole = pole, .parallel = true, .height = 7.05, .drive_height = 1.2})};
	REQUIRE(behind.has_value());
	CHECK(behind->seat == doctest::Approx(0.2 + 0.25));
	CHECK(pieces(*behind, "h160").size() == 5);
	auto const beside{catenary::assemble_disconnector(catalog, {.pole = pole, .height = 7.05, .drive_height = 1.2})};
	REQUIRE(beside.has_value());
	CHECK(beside->seat == doctest::Approx(0.08 + 0.25));
}

TEST_CASE("disconnector unit: a blade which turns and one which goes along itself") {
	std::vector<std::string> errors;
	auto const catalog{parsed("disconnector_unit 7420 base b swing -0.2 0 0.3 cradle c push 0.2 0 0 push_end 0 0 0.2 insulator i rod 0 0 -0.4 enddisconnector_unit "
	                          "disconnector_unit 7430 base b cradle c insulator i wire_ground -0.9 0 0.2 enddisconnector_unit "
	                          "disconnector_unit asea base b swing 0.3 0 0.5 cradle c push 0 0 0.1 slide 0.34 lean -30 30 insulator i rod 0 0.07 -0.1 skin t/app drive box enddisconnector_unit",
	                          errors)};
	REQUIRE(errors.empty());
	auto const open{catenary::pose_disconnector(*catalog.disconnector_unit("7420"), 1.0)};
	CHECK(open.turn == doctest::Approx(std::numbers::pi / 2));
	CHECK(open.blade[0] == doctest::Approx(-0.2));
	CHECK(open.joint[0] == doctest::Approx(-0.2));
	CHECK(open.joint[1] == doctest::Approx(0.5));
	auto const &asea{*catalog.disconnector_unit("asea")};
	CHECK(asea.drive == "box");
	auto const closed{catenary::pose_disconnector(asea, 0.0)};
	auto const moved{catenary::pose_disconnector(asea, 1.0)};
	CHECK(closed.blade[0] == doctest::Approx(0.3));
	CHECK(moved.blade[0] == doctest::Approx(0.64));
	CHECK(moved.turn == 0.0);
	CHECK(moved.joint == closed.joint);
	CHECK(closed.lean == doctest::Approx(-std::numbers::pi / 6));
	CHECK(moved.lean == doctest::Approx(std::numbers::pi / 6));
	// the one chosen, as long as it is in the catalogue and has an earthing contact as the card does
	CHECK(catenary::unit_of_disconnector(catalog, "asea", false)->name == "asea");
	CHECK(catenary::unit_of_disconnector(catalog, "asea", true)->name == "7430");
	CHECK(catenary::unit_of_disconnector(catalog, "none", false)->name == "7420");
	CHECK(catenary::unit_of_disconnector(catalog, "", false)->name == "7420");
}

TEST_CASE("disconnector unit: the terminal on an insulator which tilts goes with it") {
	std::vector<std::string> errors;
	auto const catalog{parsed("disconnector_unit 7440 base b swing 0.1 0 0 cradle c push -0.2 0 0 push_end 0 0 0.2 insulator i rod 0 0 -0.3 wire_in 0.1 0.05 0.3 wire_in_moves enddisconnector_unit "
	                          "disconnector_unit 7420 base b swing 0.1 0 0 cradle c push -0.2 0 0 push_end 0 0 0.2 insulator i rod 0 0 -0.3 wire_in 0.1 0.05 0.3 enddisconnector_unit",
	                          errors)};
	REQUIRE(errors.empty());
	auto const &tilting{*catalog.disconnector_unit("7440")};
	auto const closed{catenary::disconnector_wire_in(tilting, catenary::pose_disconnector(tilting, 0.0))};
	CHECK(closed[0] == doctest::Approx(0.1));
	CHECK(closed[2] == doctest::Approx(0.3));
	// a quarter of a turn away from the other insulator
	auto const open{catenary::disconnector_wire_in(tilting, catenary::pose_disconnector(tilting, 1.0))};
	CHECK(open[0] == doctest::Approx(0.4));
	CHECK(open[1] == doctest::Approx(0.05));
	CHECK(open[2] == doctest::Approx(0.0).epsilon(1e-9));
	auto const &standing{*catalog.disconnector_unit("7420")};
	CHECK(catenary::disconnector_wire_in(standing, catenary::pose_disconnector(standing, 1.0)) == standing.wire_in);
}
