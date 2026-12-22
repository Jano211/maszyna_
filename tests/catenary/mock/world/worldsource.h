#pragma once
#include <cstddef>
#include <string>
#include <string_view>
// atrapa: bez pakietów world.source
namespace world_source {
struct write_counts { std::size_t written { 0 }; };
inline std::string StoredFileName( std::string const &, std::string const & ) { return {}; }
inline std::string StoreFile( std::string const &, std::string_view, std::string_view, write_counts & ) { return {}; }
}
