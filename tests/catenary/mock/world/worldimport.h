#pragma once
#include "world/worldgeometry.h"
// atrapa: bez world.planet
namespace world_geometry {
struct scenery_placement;
inline scenery_placement const *current_scenery_placement() { return nullptr; }
}
