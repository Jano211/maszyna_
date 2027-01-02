/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/

#include "stdafx.h"

#include "world/catenary_guy_kit.h"

#include <algorithm>
#include <cmath>

namespace
{

// how far behind the face of the pole the pair of rods goes through the beam
double constexpr beamHole{0.05};

// how far the rods of a top piece are spread for a pole wider than it at most
double constexpr widestSpread{1.3};

glm::dvec3 vectorOf(catenary::guy_vector const &Values)
{
	return {Values[0], Values[1], Values[2]};
}

catenary::guy_vector valuesOf(glm::dvec3 const &Vector)
{
	return {Vector.x, Vector.y, Vector.z};
}

catenary::guy_piece pieceAt(std::string const &Part, glm::dvec3 const &At, glm::dvec3 const &X, glm::dvec3 const &Z)
{
	return {.part = Part, .at = valuesOf(At), .axes = {valuesOf(X), valuesOf(glm::cross(Z, X)), valuesOf(Z)}, .skin = {}};
}

// the pieces of a single rod from its upper pin to the lower one. Across: level, along the pins. false: too short for them
bool addRod(catenary::guy_kit const &Kit, std::string const &Top, glm::dvec3 const &From, glm::dvec3 const &To, glm::dvec3 const &Across, std::vector<catenary::guy_piece> &Pieces)
{
	auto const length{glm::distance(From, To)};
	auto const begin{Kit.links.empty() ? Kit.topLength : Kit.linksAt + Kit.linksLength};
	auto const end{length - Kit.bottomLength};
	if (end <= begin)
		return false;
	auto const up{(From - To) / length};
	// the pins go along Y of the models of a single rod, and along X of those of a pair
	auto const x{glm::normalize(Kit.pairTop > 0.0 ? Across - up * glm::dot(Across, up) : glm::cross(Across, up))};
	Pieces.push_back(pieceAt(Top, From, x, up));
	if (false == Kit.links.empty())
		Pieces.push_back(pieceAt(Kit.links, From - up * Kit.linksAt, x, up));
	Pieces.push_back(pieceAt(Kit.rod, From - up * begin, x, up));
	Pieces.back().stretch = end - begin;
	Pieces.push_back(pieceAt(Kit.bottom, To, x, up));
	return true;
}

} // namespace

namespace catenary
{

guy_vector guy_top(guy_kit const &Kit, guy_line const &Line)
{
	return Kit.pairTop > 0.0 ? valuesOf(vectorOf(Line.axis) - vectorOf(Line.way) * (Line.along + beamHole)) : Line.axis;
}

std::vector<guy_piece> assemble_guy(guy_kit const &Kit, guy_line const &Line, std::string_view const Ground)
{
	// the eyes of a single rod lie against the faces of the pole, on the pin through it: the piece which has to give the least for that.
	// A pair of rods goes through a beam, which only has to be long enough
	auto const single{Kit.pairTop <= 0.0};
	auto const spreadOf = [&Line](guy_kit::top_piece const &Piece) { return Line.across / Piece.widest; };
	auto const top{single ? std::ranges::min_element(Kit.tops, {}, [&spreadOf](guy_kit::top_piece const &Piece) { return std::abs(std::log(spreadOf(Piece))); })
	                      : std::ranges::find_if(Kit.tops, [&Line](guy_kit::top_piece const &Piece) { return Piece.widest >= Line.across; })};
	if (top == Kit.tops.end() || (single && spreadOf(*top) > widestSpread))
		return {};
	glm::dvec3 const up{0.0, 1.0, 0.0};
	auto const way{vectorOf(Line.way)};
	auto const across{glm::cross(way, up)};
	auto const from{vectorOf(guy_top(Kit, Line))};
	auto const to{vectorOf(Line.ground)};
	std::vector<guy_piece> pieces;
	if (single)
	{
		if (false == addRod(Kit, top->model, from, to, across, pieces))
			return {};
		pieces.front().spread = spreadOf(*top);
	}
	else
	{
		for (auto const side : {1.0, -1.0})
			if (false == addRod(Kit, top->model, from + across * (side * Kit.pairTop), to + across * (side * Kit.pairBottom), across, pieces))
				return {};
	}
	if (auto const ground{std::ranges::find(Kit.grounds, Ground, &guy_kit::ground_piece::model)}; single && ground != Kit.grounds.end())
	{
		auto foot{ground->upright ? pieceAt(ground->model, to, -way, up) : pieces.back()};
		foot.part = ground->model;
		foot.skin = ground->skin;
		pieces.push_back(foot);
	}
	else if (single && false == Kit.head.empty())
	{
		auto head{pieces.back()};
		head.part = Kit.head;
		head.skin = Kit.headSkin;
		pieces.push_back(head);
	}
	if (false == Kit.beam.empty())
		pieces.push_back(pieceAt(Kit.beam, vectorOf(Line.axis) - way * Line.along, across, up));
	if (false == Kit.anchor.empty())
		pieces.push_back(pieceAt(Kit.anchor, to - way * Kit.anchorPin[0] - up * Kit.anchorPin[1], across, up));
	return pieces;
}

} // namespace catenary
