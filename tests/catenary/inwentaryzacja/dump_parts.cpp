// zrzut czesci zlozonych dla kazdego schematu (inwentaryzacja wzgledem kart): karta wyk | czesci | uwagi
#include "stdafx.h"
#include "world/catenary_scene.h"
#include "world/catenary_cantilever.h"
#include "world/catenary_network.h"
#include "simulation/simulation.h"
#include "rendering/renderer.h"
#include "utilities/Globals.h"
#include "utilities/Logs.h"
#include <cstdio>
#include <map>
#include <string>
#include <vector>
mock_renderer Renderer, *GfxRenderer { &Renderer };
mock_globals Global;
namespace simulation { mock_table<TTraction> Traction; mock_table<TAnimModel> Instances; mock_state State; }
std::vector<std::string> errors, logs;
void ErrorLog( std::string const &Message ) { errors.push_back( Message ); }
void WriteLog( const char *Message ) { logs.emplace_back( Message ); }
int main( int, char *argv[] ) {
    Global.asCurrentSceneryPath = "tests/catenary/";
    catenary::types().directory( argv[ 1 ] );
    catenary_scene_data( argv[ 1 ] );
    std::string const poletype { argv[ 2 ] };
    auto const *catalog { catenary_scene_catalog() };
    for( auto const &[ key, scheme ] : catalog->schemes() ) {
        catenary::cantilever_result best;
        std::size_t bestwarn { 1000 };
        bool any { false };
        for( double extra : { 0.10, 0.15, 0.20, 0.25, 0.30 } ) {
            catenary::suspension entry;
            entry.range_max = 1000; entry.card = key.first; entry.execution = key.second;
            entry.has_at = true; entry.at[ 0 ] = 0.0; entry.at[ 1 ] = 5.8; entry.at[ 2 ] = 100.0;
            entry.has_pole = true; entry.pole_type = poletype;
            auto const a { 0.5 * ( scheme.reach_min + scheme.reach_max ) };
            entry.pole[ 0 ] = -( std::min( a, 4.5 ) + extra ); entry.pole[ 1 ] = 0.2; entry.pole[ 2 ] = 100.0;
            catenary::cantilever_result r;
            if( false == catenary_scene_probe( entry, r ) ) { continue; }
            any = true;
            if( r.warnings.size() < bestwarn ) { bestwarn = r.warnings.size(); best = r; }
        }
        std::printf( "%04d %d |", key.first, key.second );
        if( false == any ) { std::printf( " NIE SKLADA SIE\n" ); continue; }
        std::map<std::string, int> count;
        for( auto const &p : best.parts ) { ++count[ p.part ]; }
        for( auto const &[ part, n ] : count ) { std::printf( " %s x%d", part.c_str(), n ); }
        std::printf( " | %zu uwag\n", best.warnings.size() );
    }
}
