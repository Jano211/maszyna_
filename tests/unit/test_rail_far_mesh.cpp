#include "stdafx.h"

#include "doctest.h"

#include "world/RailFarMesh.h"
#include "world/Segment.h"
#include "world/Track.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numbers>

// the mesh of a rail drawn from afar (world/RailFarMesh.h)

namespace
{

// the outline of a rail: its foot, web and head, the top of the head level
gfx::vertex_array railProfile()
{
	return {
	    {{0.111f, -0.180f, 0.f}, {1.000f, 0.000f, 0.f}, {0.00f, 0.f}},
	    {{0.046f, -0.150f, 0.f}, {0.707f, 0.707f, 0.f}, {0.15f, 0.f}},
	    {{0.044f, -0.050f, 0.f}, {0.707f, -0.707f, 0.f}, {0.25f, 0.f}},
	    {{0.073f, -0.038f, 0.f}, {0.707f, -0.707f, 0.f}, {0.35f, 0.f}},
	    {{0.072f, -0.010f, 0.f}, {0.707f, 0.707f, 0.f}, {0.40f, 0.f}},
	    {{0.052f, 0.000f, 0.f}, {0.000f, 1.000f, 0.f}, {0.45f, 0.f}},
	    {{0.036f, 0.000f, 0.f}, {0.000f, 1.000f, 0.f}, {0.50f, 0.f}},
	    {{0.020f, 0.000f, 0.f}, {0.000f, 1.000f, 0.f}, {0.55f, 0.f}},
	    {{0.000f, -0.010f, 0.f}, {-0.707f, 0.707f, 0.f}, {0.60f, 0.f}},
	    {{0.028f, -0.050f, 0.f}, {-0.707f, -0.707f, 0.f}, {0.75f, 0.f}},
	    {{0.026f, -0.150f, 0.f}, {-0.707f, 0.707f, 0.f}, {0.85f, 0.f}},
	};
}

// a rail along a path, 4 m of the texture
gfx::vertex_array loft(TSegment &Path)
{
	gfx::vertex_array mesh;
	REQUIRE(Path.RenderLoft(mesh, {0.0, 0.0, 0.0}, railProfile(), false, 4.0));
	return mesh;
}

// how far a point lies from the nearest edge along the path of the mesh
float distanceToEdges(glm::vec3 const &Point, gfx::vertex_array const &Mesh)
{
	auto nearest{1e9f};
	for (std::size_t index{0}; index + 1 < Mesh.size(); index += 2)
	{
		auto const from{Mesh[index].position};
		auto const chord{Mesh[index + 1].position - from};
		auto const share{std::clamp(glm::dot(Point - from, chord) / glm::dot(chord, chord), 0.f, 1.f)};
		nearest = std::min(nearest, glm::distance(Point, from + share * chord));
	}
	return nearest;
}

// a quarter of a circle, divided every Step metres
struct quarter
{
	quarter(double const Radius, double const Step)
	{
		auto const reach{Radius * 4.0 / 3.0 * (std::numbers::sqrt2 - 1.0)};
		path.Init({0.0, 0.0, 0.0}, {0.0, 0.0, reach}, {Radius - reach, 0.0, Radius}, {Radius, 0.0, Radius}, Step);
	}
	TTrack track{scene::node_data{}};
	TSegment path{&track};
};

} // namespace

TEST_CASE("far rail: a straight is one step from end to end, its ends and its texture where they were")
{
	TTrack track{scene::node_data{}};
	TSegment path{&track};
	path.Init({0.0, 0.0, 0.0}, {0.0, 0.0, 100.0}, 10.0);
	auto const rail{loft(path)};
	REQUIRE(rail.size() == 10 * 11 * 2);

	auto const simpler{track_rails::FarRail(rail, 11)};
	// one step of fewer points than the 11 of the profile
	REQUIRE(simpler.size() < 11 * 2);
	REQUIRE(simpler.size() >= 6 * 2);
	// the top of the head where it was
	CHECK(std::ranges::max(simpler, {}, [](gfx::basic_vertex const &Vertex) { return Vertex.position.y; }).position.y == doctest::Approx(0.f));
	CHECK(simpler.front().position == rail.front().position);
	CHECK(simpler.back().position == rail.back().position);
	// 100 m of a texture of 4 m
	for (std::size_t index{0}; index < simpler.size(); index += 2)
		CHECK(simpler[index].texture.y - simpler[index + 1].texture.y == doctest::Approx(25.f));
}

TEST_CASE("far rail: a curve keeps within the tolerance in far fewer steps")
{
	quarter curve{300.0, 1.5};
	auto const rail{loft(curve.path)};
	auto const simpler{track_rails::FarRail(rail, 11)};
	// chords of some 4.9 m in place of 1.5 m
	CHECK(simpler.size() * 3 < rail.size());
	auto furthest{0.f};
	// the first point of the profile, which always stays, at each section
	for (std::size_t index{0}; index < rail.size(); index += 2 * 11)
		furthest = std::max(furthest, distanceToEdges(rail[index].position, simpler));
	CHECK(furthest > 0.f);
	CHECK(furthest <= 0.0101f);
	// the next track takes on where this one ends
	CHECK(simpler.back().position == rail.back().position);

	// the finer the tolerance, the more of it stays
	auto const finer{track_rails::FarRail(rail, 11, 0.001)};
	CHECK(finer.size() > simpler.size());
}

TEST_CASE("far rail: a short step up in the middle isn't smoothed away")
{
	TTrack track{scene::node_data{}};
	TSegment path{&track};
	path.Init({0.0, 0.0, 0.0}, {0.0, 0.0, 30.0}, 10.0);
	auto rail{loft(path)};
	// the section 10 m along raised by 5 cm, as the end of the first step and the start of the second one
	for (std::size_t point{0}; point < 11; ++point)
	{
		rail[2 * point + 1].position.y += 0.05f;
		rail[2 * (11 + point)].position.y += 0.05f;
	}
	auto const simpler{track_rails::FarRail(rail, 11)};
	CHECK(std::ranges::any_of(simpler, [](gfx::basic_vertex const &Vertex) { return Vertex.position.y > 0.049f; }));
}

TEST_CASE("far rail: a strip of another layout comes back as it was")
{
	CHECK(track_rails::FarRail({}, 11).empty());
	gfx::vertex_array const odd(7);
	CHECK(track_rails::FarRail(odd, 11).size() == 7);
	CHECK(track_rails::FarRail(odd, 0).size() == 7);
}
