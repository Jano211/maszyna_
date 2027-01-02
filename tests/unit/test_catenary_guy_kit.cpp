#include "stdafx.h"

#include "doctest.h"

#include "catenary_catalog_text.h"
#include "world/catenary_guy_kit.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ranges>
#include <string>
#include <vector>

// a guy of a pole put together from models (world/catenary_guy_kit.h)

namespace
{

glm::dvec3 vectorOf(catenary::guy_vector const &Values)
{
	return {Values[0], Values[1], Values[2]};
}

// the rods round the pole, as on the card 1550
catenary::guy_kit single()
{
	catenary::guy_kit kit;
	kit.tops = {{"top-210", 0.19}, {"top-410", 0.39}};
	kit.topLength = 2.1;
	kit.rod = "rod";
	kit.bottom = "bottom";
	kit.bottomLength = 0.29;
	return kit;
}

// 7 m up and 8 m along +x, the pole 0.14 m wide across the guy
catenary::guy_line line()
{
	return {.axis = {0.0, 7.0, 0.0}, .ground = {8.0, 0.0, 0.0}, .way = {1.0, 0.0, 0.0}, .along = 0.19, .across = 0.14};
}

catenary::guy_piece const &piece(std::vector<catenary::guy_piece> const &Pieces, std::string const &Part)
{
	auto const found{std::ranges::find(Pieces, Part, &catenary::guy_piece::part)};
	REQUIRE(found != Pieces.end());
	return *found;
}

// the axes of a model are square to each other and make no mirror image of it
void checkAxes(catenary::guy_piece const &Piece)
{
	auto const x{vectorOf(Piece.axes[0])};
	auto const y{vectorOf(Piece.axes[1])};
	auto const z{vectorOf(Piece.axes[2])};
	CHECK(glm::length(x) == doctest::Approx(1.0));
	CHECK(glm::length(z) == doctest::Approx(1.0));
	CHECK(glm::dot(x, z) == doctest::Approx(0.0));
	CHECK(glm::length(glm::cross(x, y) - z) < 1e-9);
}

} // namespace

TEST_CASE("guy kit: a foundation chosen in place of the head, a pile of them upright")
{
	auto kit{single()};
	kit.head = "head";
	kit.grounds = {{"other", "concrete", false}, {"pile", "piles", true}};
	auto const leaning{catenary::assemble_guy(kit, line(), "other")};
	REQUIRE(leaning.size() == 4);
	CHECK(piece(leaning, "other").axes == piece(leaning, "bottom").axes);
	CHECK(piece(leaning, "other").skin == "concrete");

	auto const upright{catenary::assemble_guy(kit, line(), "pile")};
	REQUIRE(upright.size() == 4);
	auto const &pile{piece(upright, "pile")};
	checkAxes(pile);
	CHECK(pile.at == piece(upright, "bottom").at);
	CHECK(pile.axes[2][1] == doctest::Approx(1.0));
	CHECK(pile.axes[0][0] == doctest::Approx(-1.0)); // its eye looks at the pole
	CHECK(piece(catenary::assemble_guy(kit, line(), "gone"), "head").part == "head");
}

TEST_CASE("guy kit: the head of the foundation goes on in line with the rod")
{
	auto kit{single()};
	kit.head = "head";
	kit.headSkin = "concrete";
	auto const pieces{catenary::assemble_guy(kit, line())};
	REQUIRE(pieces.size() == 4);
	auto const &head{piece(pieces, "head")};
	auto const &bottom{piece(pieces, "bottom")};
	CHECK(head.at == bottom.at);
	CHECK(head.axes == bottom.axes);
	CHECK(head.skin == "concrete");
	CHECK(bottom.skin.empty());
}

TEST_CASE("guy kit: the rod fills what the pieces at its ends leave")
{
	auto const pieces{catenary::assemble_guy(single(), line())};
	REQUIRE(pieces.size() == 3);
	std::ranges::for_each(pieces, checkAxes);
	auto const length{std::hypot(7.0, 8.0)};
	auto const down{glm::dvec3{8.0, -7.0, 0.0} / length};
	auto const &rod{piece(pieces, "rod")};
	CHECK(rod.stretch == doctest::Approx(length - 2.1 - 0.29));
	// it begins at the end of the top piece and hangs along the guy
	CHECK(glm::distance(vectorOf(rod.at), glm::dvec3{0.0, 7.0, 0.0} + down * 2.1) < 1e-9);
	CHECK(glm::distance(vectorOf(rod.axes[2]), -down) < 1e-9);
	CHECK(glm::distance(vectorOf(piece(pieces, "bottom").at), glm::dvec3{8.0, 0.0, 0.0}) < 1e-9);
	// the pins of the top piece go level across the guy, along its Y
	CHECK(std::abs(piece(pieces, "top-210").axes[1][2]) == doctest::Approx(1.0));
}

TEST_CASE("guy kit: the top piece goes round the pole, none round one too wide")
{
	auto wide{line()};
	wide.across = 0.38;
	piece(catenary::assemble_guy(single(), wide), "top-410");
	// a little wider than the piece: its rods give way, and the eyes touch the faces
	wide.across = 0.212;
	CHECK(piece(catenary::assemble_guy(single(), wide), "top-210").spread == doctest::Approx(0.212 / 0.19));
	wide.across = 0.6;
	CHECK(catenary::assemble_guy(single(), wide).empty());
	// no room for the pieces
	auto close{line()};
	close.axis[1] = 1.0;
	close.ground[0] = 1.0;
	CHECK(catenary::assemble_guy(single(), close).empty());
}

TEST_CASE("guy kit: the links of an insulated one go between the top piece and the rod")
{
	auto kit{single()};
	kit.links = "links";
	kit.linksAt = 2.07;
	kit.linksLength = 0.69;
	auto const pieces{catenary::assemble_guy(kit, line())};
	REQUIRE(pieces.size() == 4);
	CHECK(piece(pieces, "rod").stretch == doctest::Approx(std::hypot(7.0, 8.0) - 2.76 - 0.29));
}

TEST_CASE("guy kit: a pair of rods from the beam behind the pole to the anchor")
{
	auto kit{single()};
	kit.pairTop = 0.225;
	kit.pairBottom = 0.145;
	kit.beam = "beam";
	kit.anchor = "anchor";
	kit.anchorPin = {-0.165, -0.21};
	auto const pieces{catenary::assemble_guy(kit, line())};
	REQUIRE(pieces.size() == 8);
	std::ranges::for_each(pieces, checkAxes);
	// behind the pole, the way of the guy is its Y
	auto const &beam{piece(pieces, "beam")};
	CHECK(glm::distance(vectorOf(beam.at), glm::dvec3{-0.19, 7.0, 0.0}) < 1e-9);
	CHECK(beam.axes[1][0] == doctest::Approx(1.0));
	// the lower pins are those of the anchor
	auto const &anchor{piece(pieces, "anchor")};
	CHECK(glm::distance(vectorOf(anchor.at), glm::dvec3{8.165, 0.21, 0.0}) < 1e-9);
	std::vector<double> ends;
	for (auto const &item : pieces | std::views::filter([](auto const &Piece) { return Piece.part == "bottom"; }))
		ends.push_back(item.at[2]);
	std::ranges::sort(ends);
	REQUIRE(ends.size() == 2);
	CHECK(ends[0] == doctest::Approx(-0.145));
	CHECK(ends[1] == doctest::Approx(0.145));
}

TEST_CASE("guy kit: read from the supports catalogue, the insulated one where there is any")
{
	std::vector<std::string> errors;
	auto const catalog{test::parsed("pole P top 8 length 8 depth 0.2 0.4 width 0.12 guy_kit rods endpole "
	                                "guy_kit rods skin t/small top wide 0.39 top narrow 0.19 top_length 2.1 rod r bottom b 0.29 head h t/concrete ground g t/concrete lean ground p t/piles upright endguy_kit "
	                                "guy_kit rods-iz top narrow 0.19 top_length 2.1 links l 2.07 0.69 rod r bottom b 0.41 endguy_kit "
	                                "guy_kit pair top t 0.6 top_length 1.49 rod r bottom b 0.39 pair 0.225 0.145 beam m anchor a -0.165 -0.21 card 3.84 8 endguy_kit",
	                                errors)};
	REQUIRE(errors.empty());
	REQUIRE(catalog.pole("P") != nullptr);
	CHECK(catalog.pole("P")->guy_kit == "rods");
	auto const *rods{catalog.guy_kit("rods", false)};
	REQUIRE(rods != nullptr);
	CHECK(rods->skin == "t/small");
	CHECK(rods->tops.front().model == "narrow");
	CHECK(rods->headSkin == "t/concrete");
	REQUIRE(rods->grounds.size() == 2);
	CHECK_FALSE(rods->grounds[0].upright);
	CHECK(rods->grounds[1].upright);
	CHECK(rods->grounds[1].skin == "t/piles");
	CHECK(catalog.guy_kit("rods", true)->links == "l");
	auto const *pair{catalog.guy_kit("pair", true)};
	REQUIRE(pair != nullptr);
	CHECK(pair->anchorPin[1] == doctest::Approx(-0.21));
	CHECK(pair->rise == doctest::Approx(8.0));
	CHECK(catalog.guy_kit("none", false) == nullptr);

	// one without its rod is told of
	test::parsed("guy_kit bad top t 0.2 bottom b 0.3 endguy_kit", errors);
	CHECK(errors.size() == 1);
}
