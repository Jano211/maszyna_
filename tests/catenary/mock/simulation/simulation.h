#pragma once
#include <deque>
#include <map>
#include <sstream>
#include <vector>
#include <string>
#include "world/Traction.h"
#include "model/AnimModel.h"
template <typename Type_> struct mock_table {
    std::map<std::string, Type_ *> items;
    Type_ *find( std::string const &Name ) const { auto const lookup { items.find( Name ) }; return lookup != items.end() ? lookup->second : nullptr; }
};
namespace simulation { extern mock_table<TTraction> Traction; extern mock_table<TAnimModel> Instances; }
// atrapa wstawiania modeli do scenerii: zapamiętuje wpisy i położenia
struct mock_state {
    // alive - nieusunięta (catenary_part_delete), angles - z wpisu, potem z catenary_part_place
    struct created_model { std::string entry; std::string name; glm::dvec3 position; bool alive { true }; glm::dvec3 angles { 0.0 }; };
    std::vector<created_model> created;
    std::deque<TAnimModel> instances;
    TAnimModel *create_model( std::string const &Entry, std::string const &Name, glm::dvec3 const &Position ) {
        created_model made { Entry, Name, Position };
        if( auto const at { Entry.find( " angles " ) }; at != std::string::npos ) {
            std::istringstream words { Entry.substr( at + 8 ) };
            words >> made.angles.x >> made.angles.y >> made.angles.z;
        }
        created.push_back( made );
        auto &instance { instances.emplace_back() };
        instance.mock_index = created.size() - 1;
        return &instance;
    }
};
namespace simulation { extern mock_state State; }
