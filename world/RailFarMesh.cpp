/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/

#include "stdafx.h"

#include "world/RailFarMesh.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace
{

// how much the texture across the profile and its shading may be off where a point of it is left out
float constexpr textureTolerance{0.04f};
float constexpr normalTolerance{0.6f}; // the cosine of the angle
// how far the running surface may sink [m]: on a level crossing it lies flush with the road, which would cover it
float constexpr heightTolerance{0.002f};

// the strip by its sections along the path, one more than it has steps, and the points of its profile
struct RailStrip
{
	gfx::vertex_array const &vertices;
	std::size_t ring;

	std::size_t Steps() const
	{
		return vertices.size() / (2 * ring);
	}
	// a point of the profile at the start of a step, or at its end
	gfx::basic_vertex const &At(std::size_t const Step, std::size_t const Point, bool const End) const
	{
		return vertices[2 * (Step * ring + Point) + (End ? 1 : 0)];
	}
	gfx::basic_vertex const &Section(std::size_t const Index, std::size_t const Point) const
	{
		return Index < Steps() ? At(Index, Point, false) : At(Index - 1, Point, true);
	}
};

// where along the chord From - To the place nearest to Point lies, 0 to 1
float chordShare(glm::vec3 const &Point, glm::vec3 const &From, glm::vec3 const &To)
{
	auto const chord{To - From};
	auto const length{glm::dot(chord, chord)};
	return length > 0.f ? std::clamp(glm::dot(Point - From, chord) / length, 0.f, 1.f) : 0.f;
}

// the point of the profile can be left out between two others
bool spare(gfx::basic_vertex const &Point, gfx::basic_vertex const &From, gfx::basic_vertex const &To, float const Tolerance)
{
	auto const share{chordShare(Point.position, From.position, To.position)};
	auto const moved{Point.position - glm::mix(From.position, To.position, share)};
	if (glm::length(moved) > Tolerance || (Point.normal.y > 0.7f && moved.y > heightTolerance))
		return false;
	if (std::abs(Point.texture.x - glm::mix(From.texture.x, To.texture.x, share)) > textureTolerance)
		return false;
	auto const normal{glm::mix(From.normal, To.normal, share)};
	auto const length{glm::length(normal)};
	return length > 0.f && glm::dot(Point.normal, normal) > normalTolerance * length;
}

// of Count things in a row those to keep, the first and the last always: from each of them as far on as Fits(from, to) lets
template <typename FitsType> std::vector<std::size_t> keptOf(std::size_t const Count, FitsType const &Fits)
{
	std::vector<std::size_t> kept{0};
	while (kept.back() + 1 < Count)
	{
		auto next{kept.back() + 1};
		while (next + 1 < Count && Fits(kept.back(), next + 1))
			++next;
		kept.push_back(next);
	}
	return kept;
}

// the points of the profile to keep, by its shape at the start of the rail
std::vector<std::size_t> keptPoints(RailStrip const &Rail, float const Tolerance)
{
	return keptOf(Rail.ring, [&Rail, Tolerance](std::size_t const From, std::size_t const To) {
		for (auto point{From + 1}; point < To; ++point)
			if (false == spare(Rail.Section(0, point), Rail.Section(0, From), Rail.Section(0, To), Tolerance))
				return false;
		return true;
	});
}

// the sections between two others lie on the chords of the points kept
bool sectionsFit(RailStrip const &Rail, std::vector<std::size_t> const &Points, std::size_t const From, std::size_t const To, float const Tolerance)
{
	return std::ranges::all_of(Points, [&Rail, From, To, Tolerance](std::size_t const Point) {
		auto const &start{Rail.Section(From, Point).position};
		auto const &end{Rail.Section(To, Point).position};
		for (auto section{From + 1}; section < To; ++section)
		{
			auto const &place{Rail.Section(section, Point).position};
			auto const moved{place - glm::mix(start, end, chordShare(place, start, end))};
			if (glm::length(moved) > Tolerance || moved.y > heightTolerance)
				return false;
		}
		return true;
	});
}

} // namespace

gfx::vertex_array track_rails::FarRail(gfx::vertex_array const &Strip, std::size_t const Ring, double const Tolerance)
{
	if (Ring < 2 || Strip.empty() || Strip.size() % (2 * Ring) != 0)
		return Strip;

	RailStrip const rail{Strip, Ring};
	auto const tolerance{static_cast<float>(Tolerance)};
	auto const points{keptPoints(rail, tolerance)};
	auto const sections{keptOf(rail.Steps() + 1, [&rail, &points, tolerance](std::size_t const From, std::size_t const To) { return sectionsFit(rail, points, From, To, tolerance); })};

	gfx::vertex_array simpler;
	simpler.reserve(2 * points.size() * (sections.size() - 1));
	for (std::size_t index{1}; index < sections.size(); ++index)
	{
		auto const from{sections[index - 1]};
		auto const to{sections[index]};
		// the texture goes on along the rail as it did over the steps joined, each of which starts it anew within its first turn
		auto run{0.f};
		for (auto step{from}; step < to; ++step)
			run += rail.At(step, 0, true).texture.y - rail.At(step, 0, false).texture.y;
		for (auto const point : points)
		{
			auto const &start{simpler.emplace_back(rail.At(from, point, false))};
			auto const along{start.texture.y + run};
			simpler.emplace_back(rail.At(to - 1, point, true)).texture.y = along;
		}
	}
	return simpler;
}
