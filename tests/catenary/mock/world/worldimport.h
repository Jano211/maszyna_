#pragma once
#include <optional>
#include "stdafx.h"
#include "world/worldgeometry.h"
// atrapa: bez world.planet
namespace world_geometry {
struct scenery_placement { glm::dvec3 locate( glm::dvec3 const &World ) const { return World; } };
inline scenery_placement const *current_scenery_placement() { return nullptr; }
struct PlacementResume { explicit PlacementResume( std::optional<scenery_placement> const & ) {} };
}
