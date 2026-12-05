#pragma once
class TAnimModel {
public:
    // atrapa: położenie części (exe - scene::basic_node::location)
    glm::dvec3 location() const { return {}; }
    std::size_t mock_index { static_cast<std::size_t>( -1 ) };   // wpis w simulation::State.created
};
