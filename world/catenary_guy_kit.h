/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/

// a guy of a pole put together from models: the piece at the pole, the rod, the piece at the ground (cards 1540-1580, and 1820 with a pair
// of rods for the poles of the mining areas)

#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace catenary
{

// entry "guy_kit" of the supports catalogue. the models hang down along their Z from zero in the upper pin, but for the bottom piece, with
// its zero in the lower pin and the rod up
struct guy_kit
{
	struct top_piece
	{
		std::string model;
		double widest{0.0}; // the widest pole it goes round
	};
	// what the guy may be anchored to, in place of the head
	struct ground_piece
	{
		std::string model; // zero in the lower pin
		std::string skin; // a whole name of a texture
		bool upright{false}; // a pile: its Z up and X towards the pole; otherwise in line with the rod
	};
	std::string name;
	std::string skin; // without the word of the wear (_new, _used, ...)
	std::vector<top_piece> tops; // the narrowest first
	double topLength{0.0}; // from the upper pin to where the rod begins
	std::string links; // between the top piece and the rod, empty: none
	double linksAt{0.0};
	double linksLength{0.0};
	std::string rod; // a metre of it, made longer along Z
	std::string bottom;
	double bottomLength{0.0}; // from the lower pin up to where the rod ends
	double pairTop{0.0}; // a pair of rods: how far from the middle each is at the pole and at the ground, 0: a single one
	double pairBottom{0.0};
	std::string beam; // behind the pole, carries the pair; its X across, Y towards the guy
	std::string anchor; // in the ground: its axes as of the beam
	std::array<double, 2> anchorPin{0.0, 0.0}; // Y, Z of the pin of the anchor
	std::string head; // of the foundation (cards 23-1321, 23-1322): zero in the lower pin, in line with the rod
	std::string headSkin; // a whole name of a texture
	std::vector<ground_piece> grounds;
	double rise{0.0}; // of the guy over its lower pin and how far it reaches by the card, 0: as the guys without a kit
	double reach{0.0};
};

using guy_vector = std::array<double, 3>; // in the scenery, Y up

// where a guy goes
struct guy_line
{
	guy_vector axis{0.0, 0.0, 0.0}; // on the axis of the pole, at the height of the upper end
	guy_vector ground{0.0, 0.0, 0.0}; // the lower pin
	guy_vector way{1.0, 0.0, 0.0}; // level, from the pole to the ground end
	double along{0.0}; // half of the pole in the direction of the guy
	double across{0.0}; // the whole of it across
};

// a model of a guy in the scenery: its zero and its axes
struct guy_piece
{
	std::string part;
	guy_vector at{0.0, 0.0, 0.0};
	std::array<guy_vector, 3> axes{};
	double stretch{1.0}; // along Z
	double spread{1.0}; // along Y, the pins: the rods spread or drawn in to the faces of the pole
	std::string skin; // empty: the one of the kit
};

// the upper end of the guy on the pole
guy_vector guy_top(guy_kit const &Kit, guy_line const &Line);
// empty: none of the top pieces goes round the pole, or the guy is too short for the pieces
// Ground: one of the grounds of the kit, any other word: its head
std::vector<guy_piece> assemble_guy(guy_kit const &Kit, guy_line const &Line, std::string_view Ground = {});

} // namespace catenary
