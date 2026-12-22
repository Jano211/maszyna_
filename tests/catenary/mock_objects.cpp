#include <sstream>
// atrapa world/catenary_scene_objects.cpp: liczy usunięte części i przęsła, zapamiętuje treść przęseł łańcuchów
#include "stdafx.h"
#include "model/AnimModel.h"
#include "world/Traction.h"
#include "world/catenary_span.h"
#include "simulation/simulation.h"
#include <string>
#include <string_view>
#include <vector>
int mock_deleted_parts { 0 };
int mock_deleted_spans { 0 };
std::vector<std::string> mock_span_bodies;   // treść każdego zrobionego przęsła, po kolei
std::vector<std::string> mock_span_names;
bool mock_span_types { false };   // przęsła z typem sieci liczone wg typu (catenary_span_assign) - tylko gdzie test tego chce
void catenary_part_detach( TAnimModel * ) {}
// w testach fazy LOD ma każdy model poza 1611-11 (jak w danych)
bool catenary_model_phases( std::string const &Model ) { return Model.find( "1611-11" ) == std::string::npos; }
// osprzęt z modeli (world/catenary_fittings.cpp): w testach bez modeli - bryły zastępcze
void catenary_fittings_register() {}
void catenary_part_delete( TAnimModel *Model ) {
    ++mock_deleted_parts;
    if( Model != nullptr && Model->mock_index < simulation::State.created.size() ) { simulation::State.created[ Model->mock_index ].alive = false; }
}
void catenary_part_rail( TAnimModel *, double ) {}
int mock_placed_parts { 0 };
int mock_creaks { 0 };
void catenary_part_place( TAnimModel *Model, glm::dvec3 const &Location, glm::dvec3 const &Angles ) {
    ++mock_placed_parts;
    if( Model != nullptr && Model->mock_index < simulation::State.created.size() ) {
        simulation::State.created[ Model->mock_index ].position = Location;
        simulation::State.created[ Model->mock_index ].angles = Angles;
    }
}
void catenary_part_creak( int, glm::dvec3 const &, float ) { ++mock_creaks; }
TTraction *catenary_span_create( std::string_view Name, double, double, std::string const &Body, bool ) {
    mock_span_bodies.push_back( Body );
    mock_span_names.emplace_back( Name );
    auto *span { new TTraction() };
    span->m_name = Name;
    // jak TTraction::Load: druga linia treści to punkty przewodu (koniec 1, koniec 2), "parallel <nazwa>" - bieżnia wspólna
    std::istringstream lines { Body };
    std::string line;
    std::getline( lines, line );
    auto const point = [ & ]( glm::dvec3 &P ) { if( std::getline( lines, line ) ) { std::istringstream words { line }; words >> P.x >> P.y >> P.z; } };
    point( span->pPoint1 );
    point( span->pPoint2 );
    point( span->pPoint3 );
    point( span->pPoint4 );
    if( auto const at { Body.find( " parallel " ) }; at != std::string::npos ) { std::istringstream words { Body.substr( at + 10 ) }; words >> span->asParallel; }
    // typ sieci jak TTraction::Load (bez naciągu i dopisków): przęsło liczone wg typu - liny i przewody w catenary_span_point
    if( auto const at { Body.find( " type " ) }; at != std::string::npos && mock_span_types ) {
        std::string symbol;
        std::istringstream words { Body.substr( at + 6 ) };
        words >> symbol;
        catenary_span_assign( *span, symbol );
    }
    return span;
}
void catenary_span_delete( TTraction *Span ) { ++mock_deleted_spans; delete Span; }
// jak w exe: przęsło wczytane od nowa w miejscu; treść zapisana tak jak przy nowym przęśle, punkty i bieżnia z niej.
// Bieżnia wspólna inna niż była - false, przęsło do usunięcia i zrobienia od nowa (jak w exe)
int mock_reloaded_spans { 0 };
bool catenary_span_reload( TTraction *Span, std::string const &Name, std::string const &Body ) {
    if( Span == nullptr || Span->m_name != Name ) { return false; }
    std::string parallel;
    if( auto const at { Body.find( " parallel " ) }; at != std::string::npos ) { std::istringstream words { Body.substr( at + 10 ) }; words >> parallel; }
    if( parallel != Span->asParallel ) { return false; }
    mock_span_bodies.push_back( Body );
    mock_span_names.push_back( Name );
    std::istringstream lines { Body };
    std::string line;
    std::getline( lines, line );
    auto const point = [ & ]( glm::dvec3 &P ) { if( std::getline( lines, line ) ) { std::istringstream words { line }; words >> P.x >> P.y >> P.z; } };
    point( Span->pPoint1 );
    point( Span->pPoint2 );
    point( Span->pPoint3 );
    point( Span->pPoint4 );
    ++mock_reloaded_spans;
    return true;
}
