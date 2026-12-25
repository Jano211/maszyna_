#include "stdafx.h"
#include "doctest.h"

#include <array>
#include <sstream>
#include <string>
#include <vector>

#include "world/catenary_suspension.h"

// the clamps of the wires of a chain off its suspensions ("hold") and the suspensions a wire goes past ("free"): read and written back, a
// chain without them as before

namespace {

catenary::suspension_file parse(std::string const &text, std::vector<std::string> &errors) {
	std::istringstream stream{text};
	std::vector<std::string> tokens;
	for (std::string token; stream >> token;) {
		tokens.push_back(token);
	}
	catenary::suspension_file file;
	catenary::parse_suspensions(tokens, "test", file, errors, false);
	return file;
}

} // namespace

TEST_CASE("catenary chain: the clamps of the wires and the suspensions they go past are read and written back") {
	std::vector<std::string> errors;
	auto const file{parse("node -1 0 c1 chain power p hold messenger 1.5 7.25 30 on s2 model siec/uchwyt turn 90 hold contact -2.125 5.6 31.5 free s2 contact suspensions s1 s2 s3 endchain", errors)};
	CHECK(errors.empty());
	REQUIRE(file.chains.size() == 1);
	auto const &line{file.chains.front()};
	REQUIRE(line.holds.size() == 2);
	CHECK(line.holds[0].messenger);
	CHECK(line.holds[0].at == std::array{1.5, 7.25, 30.0});
	CHECK(line.holds[0].on == "s2");
	CHECK(line.holds[0].model == "siec/uchwyt");
	CHECK(line.holds[0].turn == 90.0);
	CHECK_FALSE(line.holds[1].messenger);
	CHECK(line.holds[1].on.empty());
	REQUIRE(line.free_wires.size() == 1);
	CHECK(line.free_wires[0].first == "s2");
	CHECK_FALSE(line.free_wires[0].second);
	CHECK(line.suspensions.size() == 3);
	auto const written{catenary::write_chain(line)};
	CHECK(written.find(" hold messenger 1.5 7.25 30 on s2 model siec/uchwyt turn 90 hold contact -2.125 5.6 31.5 free s2 contact suspensions s1 s2 s3") != std::string::npos);
	auto const again{parse(written, errors)};
	CHECK(errors.empty());
	REQUIRE(again.chains.size() == 1);
	CHECK(catenary::write_chain(again.chains.front()) == written);
}

TEST_CASE("catenary chain: a clamp moves with the origin of its file") {
	std::vector<std::string> errors;
	auto file{parse("node -1 0 c1 chain power p hold contact 1 5 30 suspensions s1 s2 endchain", errors)};
	std::array const offset{100.0, 2.0, -30.0};
	catenary::shift_suspensions(file, offset.data());
	CHECK(file.chains.front().holds.front().at == std::array{101.0, 7.0, 0.0});
	catenary::shift_suspensions(file, offset.data(), -1.0);
	CHECK(file.chains.front().holds.front().at == std::array{1.0, 5.0, 30.0});
}

TEST_CASE("catenary chain: a clamp of another wire or without its point is an error, and a chain without clamps is written as before") {
	for (std::string const wrong : {"hold rope 1 5 30", "hold contact 1 x 30", "free s2 both"}) {
		std::vector<std::string> errors;
		CHECK(parse("node -1 0 c1 chain power p " + wrong + " suspensions s1 s2 endchain", errors).chains.empty());
		CHECK_FALSE(errors.empty());
	}
	std::vector<std::string> errors;
	auto const written{catenary::write_chain(parse("node -1 0 c1 chain power p suspensions s1 s2 endchain", errors).chains.front())};
	CHECK(written.find(" hold ") == std::string::npos);
	CHECK(written.find(" free ") == std::string::npos);
}
