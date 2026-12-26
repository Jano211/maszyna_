#include "stdafx.h"
#include "doctest.h"

#include "catenary_scene_world.h"
#include "utilities/Globals.h"
#include "utilities/Logs.h"
#include "utilities/parser.h"
#include "world/catenary_network.h"
#include "world/catenary_scene.h"

#include <cstddef>
#include <format>
#include <set>
#include <sstream>
#include <string>

// what is tied to the messenger of the spans goes with it when the system height of a cantilever changes: after the change everything
// stands as after recomputing the chains by hand

namespace {

// a chain of poles every 60 m, its wires at X
std::string chainOf(std::string const &name, std::string const &card, double const x, std::string const &rest) {
	std::string text;
	std::string members;
	for (int pole = 0; pole < 5; ++pole) {
		text += std::format("node 1000 0 {0}{1} suspension scheme {2} at {3} 5.5 {4} rope {3} 7.2 {4} pole 1665 {5} 0 {4} endsuspension\n", name, pole, card, x, pole * 60, x + 3.1);
		members += std::format(" {}{}", name, pole);
	}
	return text + std::format("node -1 0 {} chain power zas1 voltage 3000 current 2500 resistivity 0.01 material cu thickness 3 state 0 type YC120-2C {} suspensions{} endchain\n", name, rest, members);
}

void load(std::string const &entries) {
	cParser parser{entries, cParser::buffer_TEXT, "", true};
	while (parser.getToken<std::string>() == "node") {
		auto const rangeMax{parser.getToken<double>()};
		auto const rangeMin{parser.getToken<double>()};
		auto const name{parser.getToken<std::string>(false)};
		auto const type{parser.getToken<std::string>()};
		catenary_scene_node(parser, type, rangeMax, rangeMin, name, "net.txt", nullptr);
	}
	catenary_scene_resolve();
	catenary_scene_refresh();
}

// everything that stands, whatever the order it was put up in
std::multiset<std::string> standing() {
	std::multiset<std::string> lines;
	std::istringstream dump{test::catenary_world::dump(true)};
	for (std::string line; std::getline(dump, line);) {
		lines.insert(line);
	}
	return lines;
}

// the messenger of the third pole of the first chain 0.5 m lower, then all the chains recomputed: true when that moved nothing
bool followed(std::string const &entries) {
	auto const catalogue{std::string{EU07_UNIT_TESTS_DATA} + "/catenary_scene/catalogue/"};
	catenary_scene_data(catalogue);
	catenary::types().directory(catalogue);
	catenary::types().on_error = [](std::string const &message) { ErrorLog(message); };
	auto const traction{Global.bLoadTraction};
	Global.bLoadTraction = true;
	test::catenary_world::session const session{test::catenary_world::fittings::none};
	load(entries);
	auto data{*catenary_scene_get(2)};
	data.rope[1] -= 0.5;
	catenary_scene_update(2, data);
	auto const changed{standing()};
	for (std::size_t chain = 0; chain < catenary_chain_size(); ++chain) {
		catenary_chain_refresh(chain);
	}
	Global.bLoadTraction = traction;
	return changed == standing();
}

} // namespace

TEST_CASE("catenary scene: the cords of a cantilever to the messenger go with a change of the system height") {
	CHECK(followed(chainOf("a", "1206 3", 0.0, "")));
}

TEST_CASE("catenary scene: the connection of another chain to the changed one goes with its messenger") {
	CHECK(followed(chainOf("a", "1115 1", 0.0, "") + chainOf("b", "1115 1", -4.0, "connection b1 0642 a at 50")));
}
