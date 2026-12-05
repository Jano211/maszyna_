// Test danych i geometrii: typy czytane z plików jak w symulatorze, porównanie z tablicami długości wieszaków z katalogu.
#include "world/catenary_network.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>

int main( int argc, char *argv[] ) {
    auto &registry { catenary::types() };
    registry.directory( argc > 1 ? argv[ 1 ] : "tests/catenary/data" );
    int errors { 0 };
    registry.on_error = [ & ]( std::string const &Message ) { std::printf( "  LOG: %s\n", Message.c_str() ); ++errors; };

    std::map<int, std::map<int, std::vector<double>>> lengths;
    {
        std::ifstream file { argc > 2 ? argv[ 2 ] : "tests/catenary/katalog_dlugosci.txt" };
        if( !file ) { std::cerr << "brak pliku z tablicami dlugosci\n"; return 2; }
        std::string line;
        while( std::getline( file, line ) ) {
            if( line.empty() || line[ 0 ] == '#' ) { continue; }
            std::istringstream stream { line };
            std::string kind; int code, span; stream >> kind >> code >> span;
            std::vector<double> values; double value;
            while( stream >> value ) { values.push_back( value ); }
            lengths[ code ][ span ] = values;
        }
    }
    struct entry { char const *symbol; int code; double tolerance; };
    entry const entries[] { { "C120-2C", 3, 1.5 }, { "C95-C", 10, 1.5 }, { "YC120-2C150", 20, 1.5 }, { "YwsC120-2C", 26, 1.5 }, { "YwsC120-2C-M", 30, 1.5 },
                            { "2C120-2C-3", 32, 3.0 }, { "2C120-2C-4", 35, 1.5 }, { "YC150-2CS150", 36, 1.5 }, { "YC120-2CS150", 37, 1.5 } };
    bool failed { false };
    long total { 0 };
    for( auto const &item : entries ) {
        auto const *definition { registry.find( item.symbol ) };
        if( definition == nullptr ) { std::printf( "%s: typ nie wczytany\n", item.symbol ); failed = true; continue; }
        if( definition->type.code != item.code ) { std::printf( "%s: zly kod\n", item.symbol ); failed = true; }
        double sumsquares { 0.0 }, worst { 0.0 }; long count { 0 };
        for( auto const &row : lengths[ item.code ] ) {
            auto const span { static_cast<double>( row.first ) };
            auto const gaps { registry.hanger_gaps( definition->hanger_table, span ) };
            // przęsło poziome wzdłuż osi X, lina na wysokości konstrukcyjnej typu
            auto const hk { definition->type.structure_height };
            catenary::span_points points { { 0, 5, 0 }, { span, 5, 0 }, { 0, 5 + hk, 0 }, { span, 5 + hk, 0 } };
            std::vector<catenary::vec3> lines; std::string error;
            if( false == catenary::build_span_lines( *definition, gaps, points, 0.04, lines, error ) ) { std::printf( "%s %d m: %s\n", item.symbol, row.first, error.c_str() ); failed = true; continue; }
            // wieszaki to odcinki pionowe kończące się na przewodzie jezdnym: górny punkt, potem punkt na przewodzie
            auto const hangers { row.second.size() };
            std::vector<catenary::vec3> hangerlines;
            for( std::size_t index = 0; index + 1 < lines.size(); index += 2 ) {
                if( std::abs( lines[ index + 1 ].y - 5.0 ) < 1e-9 && lines[ index ].y > 5.001 && std::abs( lines[ index ].x - lines[ index + 1 ].x ) < 1e-9 ) {
                    hangerlines.push_back( lines[ index ] ); hangerlines.push_back( lines[ index + 1 ] );
                }
            }
            if( gaps.size() != hangers + 1 || hangerlines.size() != 2 * hangers ) { std::printf( "%s %d m: inna liczba wieszakow\n", item.symbol, row.first ); failed = true; continue; }
            for( std::size_t index = 0; index < hangers; ++index ) {
                if( row.second[ index ] <= 0.0 ) { continue; }
                auto const &top { hangerlines[ 2 * index ] };
                auto const &bottom { hangerlines[ 2 * index + 1 ] };
                // w tablicach długość wieszaka linki Y jest pomniejszona o korektę typu
                auto const iny { definition->type.y_hanger_drop > 0.0 && ( top.x < 0.5 * definition->type.y_length( span ) || top.x > span - 0.5 * definition->type.y_length( span ) ) };
                auto const length { top.y - bottom.y - ( iny ? definition->type.y_hanger_drop : 0.0 ) };
                auto const difference { std::round( length * 100.0 ) - row.second[ index ] };
                sumsquares += difference * difference; ++count;
                if( std::abs( difference ) > std::abs( worst ) ) { worst = difference; }
                if( std::abs( bottom.y - 5.0 ) > 1e-9 || std::abs( std::abs( bottom.z ) - ( definition->type.contact_count > 1 ? 0.04 : 0.0 ) ) > 1e-9 ) { std::printf( "%s %d m: wieszak nie konczy sie na przewodzie\n", item.symbol, row.first ); failed = true; }
            }
        }
        auto const rms { std::sqrt( sumsquares / count ) };
        std::printf( "kod %2d %-13s wartosci %4ld  blad sr.kw. %.2f cm  najwiekszy %+.0f cm  %s\n", item.code, item.symbol, count, rms, worst, rms <= item.tolerance ? "OK" : "ZA DUZO" );
        failed = failed || rms > item.tolerance;
        total += count;
    }
    std::printf( "razem porownano %ld wartosci, komunikatow o bledach danych: %d\n", total, errors );
    failed = failed || errors > 0;

    // rozpiętości niecałkowite i spoza tablic; przęsło obrócone w poziomie, ze spadkiem i z liną przesuniętą w bok
    {
        auto const *definition { registry.find( "YwsC120-2C" ) };
        for( double const span : { 3.0, 8.0, 17.3, 23.4, 24.5, 41.6, 42.4, 63.4, 69.5, 70.49, 73.0, 95.0 } ) {
            auto const gaps { registry.hanger_gaps( definition->hanger_table, span ) };
            double sum { 0.0 }, largest { 0.0 };
            for( auto const gap : gaps ) { sum += gap; largest = std::max( largest, gap ); }
            auto const dx { span * 0.6 }, dz { span * 0.8 };
            catenary::span_points points { { 100, 5.6, 200 }, { 100 + dx, 5.2, 200 + dz }, { 100.2, 7.3, 200 }, { 100 + dx - 0.2, 6.6, 200 + dz } };
            std::vector<catenary::vec3> lines; std::string error;
            auto const built { catenary::build_span_lines( *definition, gaps, points, 0.04, lines, error ) };
            bool finite { true };
            for( auto const &point : lines ) { finite = finite && std::isfinite( point.x + point.y + point.z ); }
            // 95 m przy tej wysokości liny to przęsło niewykonalne; od 2026-10-30 (22b187d) i tak się rysuje: najpierw bez linek Y,
            // potem jako odcinek bez wieszaków, lina podciągnięta nad przewód - zamiast rysowania po staremu
            auto const expected { true };
            auto const good { built == expected && finite && std::abs( sum - span ) < 1e-6 && largest < 4.6 && ( built || false == error.empty() ) };
            std::printf( "przeslo %6.2f m: wieszakow %2zu, najwiekszy odstep %.2f m, odcinkow %3zu  %s %s\n",
                span, gaps.size() - 1, largest, built ? lines.size() / 2 : 0, good ? "OK" : "BLAD", error.c_str() );
            failed = failed || !good;
        }
    }
    // linka Y na styku przęseł: połówki z dwóch przęseł mają się spotkać w osi podwieszenia
    {
        auto const *definition { registry.find( "YwsC120-2C" ) };
        auto const solve = [ & ]( double const Span, bool const Ystart, bool const Yend ) {
            catenary::span_points points { { 0, 5, 0 }, { Span, 5, 0 }, { 0, 6.7, 0 }, { Span, 6.7, 0 } };
            catenary::span_solution solution; std::string error;
            if( false == catenary::solve_span_points( *definition, registry.hanger_gaps( definition->hanger_table, Span ), points, Ystart, Yend, solution, error ) ) { std::printf( "blad: %s\n", error.c_str() ); }
            return solution;
        };
        // dwa jednakowe przęsła: uzgodnienie nie może niczego zmienić
        {
            auto left { solve( 61, true, true ) }; auto const right { solve( 61, true, true ) };
            auto const before { left.result };
            catenary::join_y( *definition, left, true, right.result.y_half_start );
            double change { 0.0 };
            for( std::size_t index = 0; index < before.hangers.size(); ++index ) { change = std::max( change, std::abs( before.hangers[ index ].length - left.result.hangers[ index ].length ) ); }
            change = std::max( change, std::abs( before.y_end.back().y - left.result.y_end.back().y ) );
            std::printf( "Y, przesla 61+61 m: zmiana po uzgodnieniu %.6f m  %s\n", change, change < 1e-9 ? "OK" : "BLAD" );
            failed = failed || change >= 1e-9;
        }
        // różne przęsła: osobno liczone połówki się rozjeżdżają, po uzgodnieniu spotykają się w osi
        {
            auto left { solve( 61, true, true ) }; auto right { solve( 70, true, true ) };
            auto const gapbefore { left.result.y_end.back().y - right.result.y_start.front().y };
            auto const lefthalf { left.result.y_half_end }, righthalf { right.result.y_half_start };
            catenary::join_y( *definition, left, true, righthalf );
            catenary::join_y( *definition, right, false, lefthalf );
            auto const gapafter { left.result.y_end.back().y - right.result.y_start.front().y };
            auto const ends { std::abs( left.result.y_end.front().y - lefthalf.junction ) + std::abs( right.result.y_start.back().y - righthalf.junction ) };
            auto const good { std::abs( gapafter ) < 1e-9 && ends < 1e-9 && std::abs( left.result.y_end.back().x - 61 ) < 1e-9 && std::abs( right.result.y_start.front().x ) < 1e-9 };
            std::printf( "Y, przesla 61+70 m: rozjazd w osi przed %.3f m, po %.6f m, konce na linie nosnej  %s\n", gapbefore, gapafter, good ? "OK" : "BLAD" );
            failed = failed || !good;
        }
        // przęsło bez Y przy jednym podwieszeniu: tam wieszaki wiszą na linie nośnej, a linki nie ma
        {
            auto const span { solve( 61, false, true ) };
            auto const &result { span.result };
            bool good { result.y_start.empty() && false == result.y_end.empty() && result.y_half_start.reach == 0.0 && result.y_half_end.reach > 0.0 };
            for( auto const &hanger : result.hangers ) {
                if( hanger.x < 8.0 ) { good = good && false == hanger.on_y && hanger.length > 1.2; }
                if( hanger.x > 53.0 ) { good = good && hanger.on_y; }
            }
            catenary::span_points points { { 0, 5, 0 }, { 61, 5, 0 }, { 0, 6.7, 0 }, { 61, 6.7, 0 } };
            std::vector<catenary::vec3> lines;
            catenary::build_lines( *definition, span, points, 0.04, lines );
            std::printf( "Y tylko przy jednym podwieszeniu: %s (odcinkow %zu)\n", good ? "OK" : "BLAD", lines.size() / 2 );
            failed = failed || !good;
        }
        // sieć z dwiema linami, bez strefy przy podwieszeniach: dolna lina na całej długości pod górną
        {
            auto const *twin { registry.find( "2C120-2C-4" ) };
            catenary::span_points points { { 0, 5, 0 }, { 65, 5, 0 }, { 0, 6.7, 0 }, { 65, 6.7, 0 } };
            catenary::span_solution solution; std::string error;
            auto good { catenary::solve_span_points( *twin, registry.hanger_gaps( twin->hanger_table, 65 ), points, false, false, solution, error ) };
            std::vector<catenary::vec3> lines;
            if( good ) { catenary::build_lines( *twin, solution, points, 0.04, lines ); }
            // odcinki: 2 przewody jezdne, górna lina, dolna lina o tej samej liczbie odcinków, wieszaki i tyle samo łączników między linami
            auto const ropes { solution.result.messenger.size() - 1 };
            good = good && lines.size() / 2 == 2 + 2 * ropes + 2 * solution.result.hangers.size();
            std::printf( "dwie liny bez strefy Y: %s\n", good ? "OK" : "BLAD" );
            failed = failed || !good;
        }
    }
    // linka Y w planie: na prostej zostaje pod liną, na łuku przechodzi łagodnym łukiem obok załomu; z obu przęseł wychodzi to samo
    {
        auto const *definition { registry.find( "YwsC120-2C" ) };
        for( double const angle : { 0.0, 0.1 } ) { // załom osi sieci przy podwieszeniu [rad]; 0,1 rad to przęsła 61 m na łuku ok. 600 m
            auto const lx { -61.0 }, rx { 61.0 * std::cos( angle ) }, rz { 61.0 * std::sin( angle ) };
            catenary::span_points const leftpoints { { lx, 5, 0 }, { 0, 5, 0 }, { lx, 6.7, 0 }, { 0, 6.7, 0 } };
            catenary::span_points const rightpoints { { 0, 5, 0 }, { rx, 5, rz }, { 0, 6.7, 0 }, { rx, 6.7, rz } };
            catenary::span_solution left, right; std::string error;
            auto const gaps { registry.hanger_gaps( definition->hanger_table, 61 ) };
            catenary::solve_span_points( *definition, gaps, leftpoints, true, true, left, error );
            catenary::solve_span_points( *definition, gaps, rightpoints, true, true, right, error );
            auto const leftside { catenary::make_y_side( left, leftpoints, true ) };
            auto const rightside { catenary::make_y_side( right, rightpoints, false ) };
            auto const leftplan { catenary::solve_y_plan( *definition, leftside, rightside ) };
            auto const rightplan { catenary::solve_y_plan( *definition, rightside, leftside ) };
            double mismatch { 0.0 };
            for( double const distance : { 0.0, 1.0, 5.0, 8.0 } ) {
                // ten sam punkt linki widziany z obu przęseł: po lewej "distance" w głąb, po prawej to ujemna odległość
                auto const a { leftplan.point( -distance ) }, b { rightplan.point( distance ) };
                mismatch = std::max( mismatch, std::hypot( a.x - b.x, a.z - b.z ) );
            }
            auto const axis { leftplan.point( 0.0 ) };
            auto const shift { std::hypot( axis.x, axis.z ) };
            auto const chord { std::hypot( 0.5 * ( leftside.junction.x + rightside.junction.x ), 0.5 * ( leftside.junction.z + rightside.junction.z ) ) };
            auto const clamp { leftplan.point( leftside.reach ) };
            auto const atclamp { std::hypot( clamp.x - leftside.junction.x, clamp.z - leftside.junction.z ) };
            std::vector<catenary::vec3> lines;
            catenary::build_lines( *definition, left, leftpoints, 0.04, lines, {}, leftplan );
            bool finite { true };
            for( auto const &point : lines ) { finite = finite && std::isfinite( point.x + point.y + point.z ); }
            auto const good { leftplan.valid && rightplan.valid && finite && mismatch < 1e-9 && atclamp < 1e-9
                           && ( angle == 0.0 ? shift < 1e-9 : std::abs( shift - 0.5 * chord ) < 1e-6 ) };
            std::printf( "Y w planie, zalom %.2f rad: linka %.3f m od osi podwieszenia (cieciwa %.3f m), roznica miedzy przeslami %.9f m, odcinkow %zu  %s\n", angle, shift, chord, mismatch, lines.size() / 2, good ? "OK" : "BLAD" );
            failed = failed || !good;
        }
    }
    // uchwyty odległościowe (2026-11-30, Iet-107 / Głowacki): 2C - 20 m bez, 40 m jeden w środku, 60 m dwa w 1/3 i 2/3; 1C - bez
    {
        auto good { true };
        std::string text;
        for( auto const *symbol : { "C120-2C", "C95-C" } ) {
            auto const *definition { registry.find( symbol ) };
            for( auto const length : { 20.0, 40.0, 60.0 } ) {
                catenary::span_points points { { 0, 5, 0 }, { length, 5, 0 }, { 0, 6.7, 0 }, { length, 6.7, 0 } };
                catenary::span_solution solution; std::string error;
                catenary::span_geometry geometry;
                if( definition == nullptr || false == catenary::solve_span_points( *definition, registry.hanger_gaps( definition->hanger_table, length ), points, false, false, solution, error ) ) { good = false; continue; }
                catenary::build_geometry( *definition, solution, points, 0.04, geometry );
                std::vector<double> at;
                for( auto const &fitting : geometry.fittings ) {
                    if( fitting.kind == catenary::fitting_kind::spacer ) { at.push_back( fitting.position.x ); good = good && std::abs( fitting.spread - 0.08 ) < 0.03; }
                }
                std::vector<double> expected;
                if( definition->type.contact_count > 1 && length > 40.0 ) { expected = { length / 3.0, 2.0 * length / 3.0 }; }
                else if( definition->type.contact_count > 1 && length > 24.0 ) { expected = { 0.5 * length }; }
                good = good && at.size() == expected.size();
                // 2026-12-04: w połowie między najbliższymi wieszakami - blisko miejsca z reguły, z dala od wieszaków
                std::vector<double> hangerx;
                for( auto const &fitting : geometry.fittings ) { if( fitting.kind == catenary::fitting_kind::wire_clamp ) { hangerx.push_back( fitting.position.x ); } }
                for( std::size_t k = 0; good && k < at.size(); ++k ) {
                    good = std::abs( at[ k ] - expected[ k ] ) < 4.0;
                    for( auto const x : hangerx ) { good = good && std::abs( x - at[ k ] ) > 0.5; }
                }
                text += " " + std::string( symbol ) + "/" + std::to_string( static_cast<int>( length ) ) + ":" + std::to_string( at.size() );
            }
        }
        std::printf( "uchwyty odleglosciowe:%s  %s\n", text.c_str(), good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // odcinek do kotwienia: bez wieszaków, liny i przewody jezdne wiszą pod własnym ciężarem
    {
        auto const *definition { registry.find( "2C120-2C-4" ) };
        catenary::span_points points { { 0, 5, 0 }, { 40, 5, 0 }, { 0, 6.7, 0 }, { 40, 5.82, 0 } };
        catenary::span_solution solution; std::string error;
        auto good { catenary::solve_span_points( *definition, {}, points, false, false, solution, error ) };
        catenary::span_geometry geometry;
        if( good ) { catenary::build_geometry( *definition, solution, points, 0.04, geometry ); }
        double lowest { 5.0 }; int hangers { 0 }, ropes { 0 };
        for( auto const &element : geometry.elements ) {
            if( element.kind == catenary::element_kind::contact ) { lowest = std::min( { lowest, element.from.y, element.to.y } ); }
            if( element.kind == catenary::element_kind::hanger ) { ++hangers; }
            if( element.kind == catenary::element_kind::messenger ) { ++ropes; }
        }
        // zwis przewodu jezdnego: w L^2 / 8 T, naciąg 1906 daN na dwa przewody Djp100
        auto const expected { 2 * 0.890 * catenary::gravity * 40 * 40 / ( 8 * 19060.0 ) };
        good = good && hangers == 0 && geometry.fittings.empty() && ropes > 20 && std::abs( ( 5.0 - lowest ) - expected ) < 0.002;
        std::printf( "odcinek do kotwienia 40 m: zwis przewodu jezdnego %.3f m (wzor %.3f m), zwis lin %.3f m  %s\n", 5.0 - lowest, expected, solution.result.sag, good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // ramiona 6207/6208 na początku przęsła: przewody 0,10 m od siebie w uchwytach, do pierwszego wieszaka przechodzą w 0,08
    {
        auto const *definition { registry.find( "C120-2C" ) };
        catenary::span_points points { { 0, 5, 0 }, { 60, 5, 0 }, { 0, 6.7, 0 }, { 60, 6.7, 0 } };
        points.contact_spread[ 0 ] = 0.10;
        catenary::span_solution solution; std::string error;
        auto good { catenary::solve_span_points( *definition, registry.hanger_gaps( definition->hanger_table, 60 ), points, false, false, solution, error ) };
        catenary::span_geometry geometry;
        if( good ) { catenary::build_geometry( *definition, solution, points, 0.04, geometry ); }
        double first { 1e9 }, atstart { 0.0 }, atend { 0.0 };
        for( auto const &hanger : solution.result.hangers ) { first = std::min( first, hanger.x ); }
        for( auto const &element : geometry.elements ) {
            if( element.kind != catenary::element_kind::contact ) { continue; }
            for( auto const *point : { &element.from, &element.to } ) {
                if( point->x < 1e-6 ) { atstart = std::max( atstart, std::abs( point->z ) ); }
                if( point->x > 60 - 1e-6 ) { atend = std::max( atend, std::abs( point->z ) ); }
            }
        }
        good = good && std::abs( atstart - 0.05 ) < 1e-6 && std::abs( atend - 0.04 ) < 1e-6 && first > 1.0;
        std::printf( "rozstaw 0,10 przy ramionach 6207/6208: w uchwycie %.3f, na drugim koncu %.3f, pierwszy wieszak %.2f m  %s\n", 2 * atstart, 2 * atend, first, good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // bryły: ściany graniastosłupów i prostopadłościanów zwrócone na zewnątrz, średnice z tabeli przewodów
    {
        auto const *definition { registry.find( "YwsC120-2C" ) };
        bool good { true };
        {
            catenary::span_geometry geometry;
            geometry.elements.push_back( { { 1, 2, 3 }, { 4, 2.5, 7 }, catenary::element_kind::messenger } );
            std::vector<catenary::solid_vertex> solid, none;
            catenary::build_solid( *definition, geometry, solid, none );
            std::vector<catenary::vec3> triangles;
            // samotny odcinek: oba końce z zaślepkami (wachlarz 6 trójkątów na koniec, normalna wzdłuż osi na zewnątrz) - sprawdzane osobno
            std::size_t caps { 0 };
            std::vector<catenary::solid_vertex> sides;
            for( std::size_t index = 0; index + 2 < solid.size(); index += 3 ) {
                auto const &n { solid[ index ].normal };
                auto const axial { ( n.x * 3 + n.y * 0.5 + n.z * 4 ) / std::sqrt( 25.25 ) };
                if( std::abs( axial ) < 0.99 ) { sides.insert( sides.end(), solid.begin() + index, solid.begin() + index + 3 ); continue; }
                ++caps;
                auto const &a { solid[ index ].position }, &b { solid[ index + 1 ].position }, &c { solid[ index + 2 ].position };
                double const ux { b.x - a.x }, uy { b.y - a.y }, uz { b.z - a.z }, vx { c.x - a.x }, vy { c.y - a.y }, vz { c.z - a.z };
                double const fx { uy * vz - uz * vy }, fy { uz * vx - ux * vz }, fz { ux * vy - uy * vx };
                // od środka odcinka (2,5; 2,25; 5) na zewnątrz, obieg zgodny z normalną
                double const mx { a.x - 2.5 }, my { a.y - 2.25 }, mz { a.z - 5 };
                good = good && ( n.x * mx + n.y * my + n.z * mz ) > 0.0 && ( fx * n.x + fy * n.y + fz * n.z ) > 0.0;
            }
            good = good && caps == 2 * 6;
            solid = sides;
            for( auto const &vertex : solid ) {
                triangles.push_back( vertex.position );
                // normalna jednostkowa, prostopadła do osi i skierowana od osi
                auto const &n { vertex.normal };
                double const px { vertex.position.x - 1 }, py { vertex.position.y - 2 }, pz { vertex.position.z - 3 };
                good = good && std::abs( n.x * n.x + n.y * n.y + n.z * n.z - 1.0 ) < 1e-9 && std::abs( n.x * 3 + n.y * 0.5 + n.z * 4 ) < 1e-9 && ( n.x * px + n.y * py + n.z * pz ) > 0.0;
            }
            good = good && none.empty() && triangles.size() == 6 * 2 * 3;
            double const ax { 3 }, ay { 0.5 }, az { 4 }, al { std::sqrt( ax * ax + ay * ay + az * az ) };
            double radius { 0.0 };
            for( std::size_t index = 0; index + 2 < triangles.size(); index += 3 ) {
                auto const &a { triangles[ index ] }, &b { triangles[ index + 1 ] }, &c { triangles[ index + 2 ] };
                double const ux { b.x - a.x }, uy { b.y - a.y }, uz { b.z - a.z }, vx { c.x - a.x }, vy { c.y - a.y }, vz { c.z - a.z };
                double const nx { uy * vz - uz * vy }, ny { uz * vx - ux * vz }, nz { ux * vy - uy * vx };
                // wektor od osi do środka trójkąta
                double const cx { ( a.x + b.x + c.x ) / 3 - 1 }, cy { ( a.y + b.y + c.y ) / 3 - 2 }, cz { ( a.z + b.z + c.z ) / 3 - 3 };
                auto const along { ( cx * ax + cy * ay + cz * az ) / al };
                double const rx { cx - along * ax / al }, ry { cy - along * ay / al }, rz { cz - along * az / al };
                good = good && ( nx * rx + ny * ry + nz * rz ) > 0.0;
                double const px { a.x - 1 }, py { a.y - 2 }, pz { a.z - 3 }; auto const pa { ( px * ax + py * ay + pz * az ) / al };
                radius = std::max( radius, std::sqrt( std::max( 0.0, px * px + py * py + pz * pz - pa * pa ) ) );
            }
            good = good && std::abs( radius - 0.007 ) < 1e-6; // lina L120: średnica 14,0 mm
        }
        {
            catenary::span_geometry geometry;
            geometry.fittings.push_back( { { 1, 2, 3 }, { 0.6, 0, 0.8 }, catenary::fitting_kind::y_clamp } );
            std::vector<catenary::solid_vertex> solid, none;
            catenary::build_solid( *definition, geometry, none, solid );
            std::vector<catenary::vec3> triangles;
            for( auto const &vertex : solid ) {
                triangles.push_back( vertex.position );
                auto const &n { vertex.normal };
                good = good && std::abs( n.x * n.x + n.y * n.y + n.z * n.z - 1.0 ) < 1e-9
                            && ( n.x * ( vertex.position.x - 1 ) + n.y * ( vertex.position.y - 2 ) + n.z * ( vertex.position.z - 3 ) ) > 0.0;
            }
            good = good && none.empty() && triangles.size() == 12 * 3;
            for( std::size_t index = 0; index + 2 < triangles.size(); index += 3 ) {
                auto const &a { triangles[ index ] }, &b { triangles[ index + 1 ] }, &c { triangles[ index + 2 ] };
                double const ux { b.x - a.x }, uy { b.y - a.y }, uz { b.z - a.z }, vx { c.x - a.x }, vy { c.y - a.y }, vz { c.z - a.z };
                double const nx { uy * vz - uz * vy }, ny { uz * vx - ux * vz }, nz { ux * vy - uy * vx };
                double const cx { ( a.x + b.x + c.x ) / 3 - 1 }, cy { ( a.y + b.y + c.y ) / 3 - 2 }, cz { ( a.z + b.z + c.z ) / 3 - 3 };
                good = good && ( nx * cx + ny * cy + nz * cz ) > 0.0;
            }
        }
        auto const hanger { catenary::wire_diameter( definition->hanger_wire ) };
        good = good && hanger > 0.003 && hanger < 0.005;
        std::printf( "bryly: sciany i normalne na zewnatrz, lina 14 mm, linka wieszaka %.1f mm (oszacowana z masy)  %s\n", hanger * 1000, good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // przęsło do kotwienia z dwiema liniami: dolna lina kończy się na podanym uchwycie (dopisek rope2), górna bez zmian
    {
        auto good { false };
        if( auto const *definition { registry.find( "2C120-2C-3" ) }; definition != nullptr ) {
            catenary::span_points points {
                { 0.0, 5.6, 0.0 }, { 0.0, 5.6, 20.0 }, { 0.0, 7.3, 0.0 }, { 0.0, 7.3, 20.0 } };
            points.messenger2_end_set = true;
            points.messenger2_end = catenary::vec3 { 0.0, 7.0, 19.6 };
            catenary::span_solution solution;
            std::string error;
            if( catenary::solve_span_points( *definition, {}, points, false, false, solution, error ) ) {
                catenary::span_geometry geometry;
                catenary::build_geometry( *definition, solution, points, 0.04, geometry );
                // ostatni punkt dolnej liny (najniższy z końców lin przy z = 20) ma być w podanym miejscu
                auto hit { false }, upper { false };
                for( auto const &element : geometry.elements ) {
                    if( element.kind != catenary::element_kind::messenger ) { continue; }
                    for( auto const &p : { element.from, element.to } ) {
                        if( std::abs( p.x - 0.0 ) < 1e-6 && std::abs( p.y - 7.0 ) < 1e-6 && std::abs( p.z - 19.6 ) < 1e-6 ) { hit = true; }
                        if( std::abs( p.y - 7.3 ) < 1e-6 && std::abs( p.z - 20.0 ) < 1e-6 ) { upper = true; }
                    }
                }
                good = hit && upper;
            }
        }
        std::printf( "dolna lina przesla do kotwienia na swoim uchwycie (rope2): %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // błędne dane: brak pliku typu i plik w starym formacie mają dać nullptr i komunikat, każdy tylko raz
    {
        auto const before { errors };
        auto const *missing { registry.find( "nie-ma-takiego" ) };
        auto const afterfirst { errors };
        registry.find( "nie-ma-takiego" );
        auto const repeated { errors != afterfirst };
        registry.directory( argc > 3 ? argv[ 3 ] : "tests/catenary" );
        auto const *old { registry.find( "stary-format" ) };
        auto const good { missing == nullptr && old == nullptr && afterfirst == before + 1 && false == repeated && errors > afterfirst };
        std::printf( "bledne typy odrzucone i zgloszone raz: %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // przęsło pochyłe (hk 1,70 przy jednym podwieszeniu, 1,30 przy drugim; Głowacki 15.2: tablica 1,30 = tablica 1,70 - 0,40):
    // wieszaki = wieszaki przęsła 1,70 minus 0,40 liniowo wzdłuż przęsła, żaden krótszy niż 0,20 m
    {
        registry.directory( argc > 1 ? argv[ 1 ] : "tests/catenary/data" );
        auto good { true };
        for( auto const *symbol : { "C120-2C", "YC120-2C" } ) {
            auto const *definition { registry.find( symbol ) };
            if( definition == nullptr ) { good = false; continue; }
            auto const solve = [ & ]( double const H0, double const H1, catenary::span_solution &Solution ) {
                catenary::span_points points;
                points.contact_start = { 0.0, 5.6, 0.0 };
                points.contact_end = { 0.0, 5.6, 60.0 };
                points.messenger_start = { 0.0, 5.6 + H0, 0.0 };
                points.messenger_end = { 0.0, 5.6 + H1, 60.0 };
                std::string error;
                return catenary::solve_span_points( *definition, registry.hanger_gaps( definition->hanger_table, 60.0 ), points, false, false, Solution, error );
            };
            catenary::span_solution flat, sloped;
            if( false == solve( 1.70, 1.70, flat ) || false == solve( 1.70, 1.30, sloped ) || flat.result.hangers.size() != sloped.result.hangers.size() ) { good = false; continue; }
            for( std::size_t k = 0; k < sloped.result.hangers.size(); ++k ) {
                auto const &h { sloped.result.hangers[ k ] };
                auto const expected { flat.result.hangers[ k ].length - 0.40 * h.x / 60.0 };
                if( std::abs( h.length - expected ) > 0.005 || h.length < 0.20 ) { good = false; }
            }
        }
        std::printf( "przeslo pochyle 1,70 -> 1,30: wieszaki liniowo -0,40 m: %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // 2C120-2C-1 (DTR PLK 2024): liny 1600 + 500 daN, dolna przechodzi w Y 14 m od przesel 36 m; przesla 30-65 m licza sie i rysuja
    {
        bool good { true };
        for( auto const &[ symbol, longest ] : { std::pair<char const *, double> { "2C120-2C-1", 65.0 }, { "2C120-2C", 70.0 } } ) {
        auto const *type { registry.find( symbol ) };
        good = good && type != nullptr;
        if( type != nullptr ) {
            for( double const span : { 30.0, 36.0, 50.0, longest } ) {
                catenary::span_points points { { 0, 5.6, 0 }, { span, 5.6, 0 }, { 0, 7.3, 0 }, { span, 7.3, 0 } };
                std::vector<catenary::vec3> lines; std::string error;
                auto const built { catenary::build_span_lines( *type, registry.hanger_gaps( type->hanger_table, span ), points, 0.04, lines, error ) };
                bool finite { true };
                for( auto const &point : lines ) { finite = finite && std::isfinite( point.x + point.y + point.z ); }
                // najnizszy punkt przewodu jezdnego: zwis wstepny 0, wiec przewod prawie poziomy (do 5 cm)
                double lowest { 1e9 };
                for( auto const &point : lines ) { if( point.y < 6.0 ) { lowest = std::min( lowest, point.y ); } }
                if( false == built || false == finite || 5.6 - lowest > 0.05 ) {
                    std::printf( "  %s %.0f m: %s %s, zwis przewodu %.3f\n", symbol, span, built ? "zbudowane" : "nie", error.c_str(), 5.6 - lowest );
                    good = false;
                }
            }
        }
        }
        std::printf( "2C120-2C-1 (30-65 m, Y 500 daN) i 2C120-2C (30-70 m): %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // skrzyzowanie nad rozjazdem (33-0561): ogranicznik tylko, gdy drugi przewod wyzej o (0; 3 cm); dwa przewody jezdne - jeden ogranicznik
    {
        using catenary::element_kind;
        auto const line = []( double X0, double Z0, double X1, double Z1, double Y, double Spacing ) {
            catenary::span_geometry g;
            // dwa przewody jezdne w rozstawie Spacing, w bok od osi (poziomo, prostopadle do przebiegu)
            auto const dx { X1 - X0 }, dz { Z1 - Z0 };
            auto const l { std::sqrt( dx * dx + dz * dz ) };
            auto const sx { -dz / l * 0.5 * Spacing }, sz { dx / l * 0.5 * Spacing };
            for( double side : { -1.0, 1.0 } ) {
                if( Spacing == 0.0 && side > 0.0 ) { break; }
                g.elements.push_back( { { X0 + side * sx, Y, Z0 + side * sz }, { X1 + side * sx, Y, Z1 + side * sz }, element_kind::contact } );
            }
            g.elements.push_back( { { X0, Y + 1.7, Z0 }, { X1, Y + 1.7, Z1 }, element_kind::messenger } );
            return g;
        };
        bool good { true };
        auto const main { line( -30.0, 0.0, 30.0, 0.0, 5.40, 0.0 ) };
        std::vector<catenary::crossing_point> found;
        // rozjazdowy pod katem, 1 cm wyzej: jeden ogranicznik w (0, 0)
        catenary::find_crossings( main, line( -30.0, -3.0, 30.0, 3.0, 5.41, 0.0 ), found );
        good = good && found.size() == 1 && std::abs( found[ 0 ].position.x ) < 1e-6 && std::abs( found[ 0 ].gap - 0.01 ) < 1e-9;
        // z drugiej strony: rozjazdowy nie jest dolnym - nic
        found.clear();
        catenary::find_crossings( line( -30.0, -3.0, 30.0, 3.0, 5.41, 0.0 ), main, found );
        good = good && found.empty();
        // rowno (0) i 5 cm (>= 3 cm): nic
        found.clear();
        catenary::find_crossings( main, line( -30.0, -3.0, 30.0, 3.0, 5.40, 0.0 ), found );
        catenary::find_crossings( main, line( -30.0, -3.0, 30.0, 3.0, 5.45, 0.0 ), found );
        good = good && found.empty();
        // dwa przewody jezdne (8 cm) na obu: cztery przeciecia, po jednym ograniczniku na kazdym dolnym przewodzie, na nim
        catenary::find_crossings( line( -30.0, 0.0, 30.0, 0.0, 5.40, 0.08 ), line( -30.0, -3.0, 30.0, 3.0, 5.42, 0.08 ), found );
        good = good && found.size() == 2 && std::abs( std::abs( found[ 0 ].position.z ) - 0.04 ) < 1e-6 && std::abs( found[ 1 ].position.z + found[ 0 ].position.z ) < 1e-6;
        // bryly: odcinek 2,0 m nad przewodem, zaciski pod nim
        std::vector<catenary::solid_vertex> wires, fittings;
        if( false == found.empty() ) { catenary::build_crossing_limiter( found[ 0 ], 0.006, wires, fittings ); }
        double low { 1e9 }, high { -1e9 }, xmin { 1e9 }, xmax { -1e9 };
        for( auto const &v : wires ) { low = std::min( low, v.position.y ); high = std::max( high, v.position.y ); xmin = std::min( xmin, v.position.x ); xmax = std::max( xmax, v.position.x ); }
        good = good && false == fittings.empty() && std::abs( ( xmax - xmin ) - 2.0 ) < 1e-6 && low > 5.40 + 0.03 + 0.006 - 1e-9;
        std::printf( "skrzyzowanie nad rozjazdem (33-0561): ogranicznik przy 1 cm, bez przy 0 i 5 cm, po jednym na przewod: %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // przewod rozjazdowy w "V" (uzytkownik 2026-11-16): przechodzi nad dolnym i wraca - raz 1,2 cm wyzej, raz 0,8 cm nizej (przyblizenie
    // geometrii); crossing_points bierze oba (|roznica| < 3 cm), group_crossings robi z nich jeden ogranicznik od pierwszego do ostatniego
    {
        using catenary::element_kind;
        catenary::span_geometry low, vee;
        low.elements.push_back( { { -30.0, 5.40, 0.0 }, { 30.0, 5.40, 0.0 }, element_kind::contact } );
        auto const vshape = [ & ]( double Half ) {
            catenary::span_geometry g;
            g.elements.push_back( { { -30.0, 5.412, -3.0 }, { 0.0, 5.402, 0.5 }, element_kind::contact } );
            g.elements.push_back( { { 0.0, 5.402, 0.5 }, { 2.0 * Half, 5.332, -3.0 }, element_kind::contact } );
            return g;
        };
        bool good { true };
        std::vector<catenary::crossing_raw> points;
        catenary::crossing_points( low, vshape( 30.0 ), catenary::kCrossingLimiterGap, points );
        good = good && points.size() == 2 && ( points[ 0 ].gap > 0.0 ) != ( points[ 1 ].gap > 0.0 );
        std::vector<catenary::crossing_point> grouped;
        catenary::group_crossings( points, grouped );
        // przejscia ok. 9 m od siebie: jeden ogranicznik rozciagniety od pierwszego do ostatniego
        good = good && grouped.size() == 1 && grouped[ 0 ].spread && std::abs( std::abs( grouped[ 0 ].last.x - grouped[ 0 ].position.x ) - std::abs( points[ 1 ].position.x - points[ 0 ].position.x ) ) < 1e-6;
        std::vector<catenary::solid_vertex> wires, fittings;
        if( false == grouped.empty() ) { catenary::build_crossing_limiter( grouped[ 0 ], 0.006, wires, fittings ); }
        double xmin { 1e9 }, xmax { -1e9 };
        for( auto const &v : wires ) { xmin = std::min( xmin, v.position.x ); xmax = std::max( xmax, v.position.x ); }
        auto const reach { std::abs( points[ 1 ].position.x - points[ 0 ].position.x ) };
        good = good && std::abs( ( xmax - xmin ) - ( reach + 2.0 ) ) < 1e-6;
        std::printf( "przewod rozjazdowy w V: dwa przejscia (%.2f m od siebie), jeden ogranicznik od pierwszego do ostatniego: %s\n", reach, good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // przewód profilowany Djp (2026-12-03): przekrój zamknięty, przeciwnie do ruchu wskazówek, pole bliskie 100 mm2 (Djp 100), starty spód
    // płaski o zadanej głębokości; bryła z przekroju - ściany na zewnątrz, w stałym pionie
    {
        auto good { true };
        double areas[ 2 ] { 0.0, 0.0 };
        double lowest[ 2 ] { 0.0, 0.0 };
        std::size_t counts[ 2 ] { 0, 0 };
        double const wears[ 2 ] { 0.0, 0.002 };
        for( int k = 0; k < 2; ++k ) {
            auto const edges { catenary::contact_profile_edges( 0.012, wears[ k ] ) };
            counts[ k ] = edges.size();
            lowest[ k ] = 1.0;
            for( std::size_t e = 0; e < edges.size(); ++e ) {
                auto const &edge { edges[ e ] };
                auto const &next { edges[ ( e + 1 ) % edges.size() ] };
                good = good && std::abs( edge.u1 - next.u0 ) < 1e-12 && std::abs( edge.v1 - next.v0 ) < 1e-12;
                areas[ k ] += 0.5 * ( edge.u0 * edge.v1 - edge.u1 * edge.v0 );
                lowest[ k ] = std::min( lowest[ k ], std::min( edge.v0, edge.v1 ) );
            }
        }
        good = good && areas[ 0 ] > 95e-6 && areas[ 0 ] < 110e-6 && areas[ 1 ] < areas[ 0 ] && std::abs( lowest[ 0 ] + 0.006 ) < 1e-9 && std::abs( lowest[ 1 ] + 0.004 ) < 1e-9
            && counts[ 0 ] >= 12 && counts[ 0 ] <= 16;
        auto const *definition { registry.find( "YwsC120-2C" ) };
        catenary::span_geometry geometry;
        geometry.elements.push_back( { { 1, 2, 3 }, { 41, 2.1, 3 }, catenary::element_kind::contact } );
        std::vector<catenary::solid_vertex> solid, none;
        catenary::contact_profile profile;
        profile.profiled = true;
        profile.wear = 0.001;
        catenary::build_solid( *definition, geometry, solid, none, profile );
        auto outward { true };
        std::size_t capped { 0 };
        for( std::size_t index = 0; index + 2 < solid.size(); index += 3 ) {
            auto const &a { solid[ index ].position }, &b { solid[ index + 1 ].position }, &c { solid[ index + 2 ].position };
            double const ux { b.x - a.x }, uy { b.y - a.y }, uz { b.z - a.z }, vx { c.x - a.x }, vy { c.y - a.y }, vz { c.z - a.z };
            double const nx { uy * vz - uz * vy }, ny { uz * vx - ux * vz }, nz { ux * vy - uy * vx };
            if( std::abs( solid[ index ].normal.x ) > 0.99 ) {
                // zaślepka końca: ściana zwrócona od środka przewodu (x = 21)
                ++capped;
                outward = outward && nx * ( a.x - 21.0 ) > 0.0 && solid[ index ].normal.x * ( a.x - 21.0 ) > 0.0;
                continue;
            }
            // środek trójkąta względem osi (oś niemal wzdłuż X; składowa wzdłuż pomijalna)
            double const cy { ( a.y + b.y + c.y ) / 3 - 2.0 - 0.1 * ( ( a.x + b.x + c.x ) / 3 - 1.0 ) / 40.0 }, cz { ( a.z + b.z + c.z ) / 3 - 3 };
            outward = outward && ( ny * cy + nz * cz ) > 0.0;
        }
        // starty spód: jedna płaska ściana więcej; na każdym końcu zaślepka - trójkąt na krawędź
        good = good && outward && none.empty() && capped == 2 * ( counts[ 0 ] + 1 ) && solid.size() == ( counts[ 0 ] + 1 ) * 12;
        std::printf( "przewod Djp 100: przekroj %zu krawedzi, pole %.1f mm2, starty 2 mm %.1f mm2, bryla %zu trojkatow, sciany na zewnatrz  %s\n",
            counts[ 0 ], areas[ 0 ] * 1e6, areas[ 1 ] * 1e6, solid.size() / 3, good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    // środek V kotwienia środkowego z dala od wieszaków (Jan 2026-12-05): wieszak w połowie przęsła - V przesunięte, uchwyty co najmniej
    // 0,25 m od wieszaków, najbliżej połowy; bez miejsca - najdalej od wieszaków, nie poza przęsłem
    {
        std::vector<double> const hangers { 4.0, 10.5, 19.0, 30.0, 41.0, 49.5, 56.0 };
        auto const center { catenary::vee_center( hangers, 60.0, 1.5, 1.5 ) };
        auto clearance { 1e9 };
        for( auto const hanger : hangers ) {
            for( auto const clamp : { center - 1.5, center, center + 1.5 } ) { clearance = std::min( clearance, std::abs( hanger - clamp ) ); }
        }
        std::vector<double> dense;
        for( int k = 0; k <= 60; ++k ) { dense.push_back( k * 0.5 ); }
        auto const crowded { catenary::vee_center( dense, 30.0, 1.5, 1.5 ) };
        auto const good { clearance >= catenary::kVeeHangerGap - 1e-9 && std::abs( center - 30.0 ) <= 0.5 && crowded - 1.5 >= 1.5 && crowded + 1.5 <= 29.5
                          && std::abs( catenary::vee_center( { 20.0, 40.0 }, 60.0, 1.5, 1.5 ) - 30.0 ) < 1e-9 };
        std::printf( "V kotwienia srodkowego: srodek %.2f m (od wieszakow %.2f m), gesto %.2f m  %s\n", center, clearance, crowded, good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    return failed ? 1 : 0;
}
