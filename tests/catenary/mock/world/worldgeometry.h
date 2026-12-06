#pragma once
// atrapa: sceneria zawsze na płaszczyźnie
namespace world_geometry {
struct body { bool curved() const { return false; } };
inline body current_body() { return {}; }
}
