#pragma once
// atrapa: sceneria zawsze na płaszczyźnie
#include "stdafx.h"
namespace world_geometry {
struct body { bool curved() const { return false; } };
inline body current_body() { return {}; }
inline glm::dvec3 view_point( glm::dvec3 const &Point ) { return Point; }
}
