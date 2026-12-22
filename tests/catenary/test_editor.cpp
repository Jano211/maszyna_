#include <chrono>
// Test części sieci trakcyjnej używanej przez edytor scenerii: tablice rozstawienia (traction_layout.txt), zapis wpisów
// podwieszeń, dodawanie / zmiana / usuwanie podwieszeń na żywo z atrapą klas symulatora
#include "stdafx.h"
#include <cctype>
#include "world/catenary_scene.h"
#include "world/catenary_span.h"
#include "world/catenary_overlap.h"
#include "world/catenary_network.h"
#include "world/catenary_layout.h"
#include "world/catenary_suspension.h"
#include "simulation/simulation.h"
#include "rendering/renderer.h"
#include "utilities/Globals.h"
#include "utilities/Logs.h"
#include "utilities/parser.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>

mock_renderer Renderer, *GfxRenderer { &Renderer };
mock_globals Global;
namespace simulation { mock_table<TTraction> Traction; mock_table<TAnimModel> Instances; mock_state State; }
std::vector<std::string> errors, logs;
void ErrorLog( std::string const &Message ) { errors.push_back( Message ); }
void WriteLog( const char *Message ) { logs.emplace_back( Message ); }
extern int mock_deleted_parts;
extern int mock_deleted_spans;
extern int mock_placed_parts;
extern int mock_creaks;
extern int mock_reloaded_spans;
extern bool mock_span_types;
extern std::vector<std::string> mock_span_bodies, mock_span_names;

int failures { 0 };
void check( bool const Good, char const *What ) { std::printf( "%s  %s\n", Good ? "OK  " : "BLAD", What ); if( false == Good ) { ++failures; } }

int main( int, char *argv[] ) {
    Global.asCurrentSceneryPath = "tests/catenary/";
    catenary::types().directory( argv[ 1 ] );
    catenary_scene_data( argv[ 1 ] );

    // 1. tablice rozstawienia
    auto const &tables { catenary_scene_layout() };
    check( tables.nominal_span( "YwsC120-2C", 1 ) == 70.0 && tables.nominal_span( "YwsC120-2C", 2 ) == 66.0, "rozpietosc nominalna YwsC120-2C 70/66 (43-0002)" );
    check( tables.nominal_span( "SKB70-C", 1 ) == 80.0 && tables.nominal_span( "nie ma", 1 ) == 0.0, "stara siec 5: 80 m, nieznana: 0" );
    check( std::abs( catenary::curve_span( 500.0, 0.40 ) - 40.0 ) < 1e-9, "luk R 500, z 0,40: a = 40 m (wykres 0008)" );
    check( catenary::span_limit( tables, "YwsC120-2C", 1, 2000.0, 0.40 ) == 70.0, "luk R 2000: ograniczenie nominalna 70 m" );
    check( std::abs( catenary::span_limit( tables, "YwsC120-2C", 1, 600.0, 0.40 ) - 2.0 * std::sqrt( 480.0 ) ) < 1e-9, "luk R 600: z wykresu 0008" );
    check( std::abs( tables.messenger_outward( 600.0 ) - 0.07 ) < 1e-9 && std::abs( tables.messenger_outward( 800.0 ) - 0.06 ) < 1e-9 && tables.messenger_outward( 0.0 ) == 0.0
        && tables.messenger_outward( 5000.0 ) == 0.0 && std::abs( tables.messenger_outward( 200.0 ) - 0.10 ) < 1e-9, "lina nosna na zewnatrz luku: tablica curve_messenger (R 600 - 7 cm, R 800 - 6 cm, prosta 0)" );
    // typy sieci na liniach (traction_lines.txt): odcinki po torze i km, opisy, i kazdy typ ma plik albo jest znanym wyjatkiem
    auto const &lines { catenary_scene_lines() };
    auto const *odd { lines.find( "61", 'N', 100.0 ) };
    auto const *even { lines.find( "61", 'P', 100.0 ) };
    check( odd != nullptr && odd->network == "YwsC120-2C" && odd->speed == 160 && even != nullptr && even->network == "YwsC120-2C-M", "linia 61 km 100: N YwsC120-2C, P YwsC120-2C-M" );
    check( lines.find( "61", 'N', 500.0 ) == nullptr && lines.find( "99999", 'N', 1.0 ) == nullptr && lines.find( "17", 'N', -0.1 ) != nullptr, "linie: poza odcinkami nic, ujemny km" );
    check( false == lines.description( "C120-2C" ).empty() && lines.description( "nie ma" ).empty() && lines.line( "1" ) != nullptr && lines.line( "1" )->name == "WARSZAWA ZACHODNIA - KATOWICE", "linie: opisy typow i nazwy" );
    check( tables.nominal_span( "SKB95-2C", 1 ) > 0.0 && tables.nominal_span( "C120-C", 1 ) > 0.0, "SKB95-2C i C120-C w tablicy" );
    double a[ 2 ] { 0.0, 0.0 }, b[ 2 ] { 100.0, 0.0 }, c[ 2 ] { 200.0, 0.0 }, d[ 2 ] { 500.0, 500.0 }, e[ 2 ] { 0.0, 1000.0 };
    check( catenary::plan_radius( a, b, c ) == 0.0 && std::abs( catenary::plan_radius( a, d, e ) - 500.0 ) < 1e-6, "promien przez trzy punkty (prosta = 0)" );
    check( catenary::reach_digit( 1.50 ) == 0 && catenary::reach_digit( 2.50 ) == 3 && catenary::reach_digit( 4.20 ) == 9 && catenary::reach_digit( 1.40 ) == -1, "pasmo A -> ostatnia cyfra karty" );
    catenary::suspension_family family;
    check( catenary::family_decade( family ) == 1110, "przechylne, prosta, do slupa: 111x" );
    family.toward_pole = false; family.curve = true; family.swinging = false;
    check( catenary::family_decade( family ) == 1240, "nieprzechylne, luk, od slupa: 124x" );

    // 2. zapis wpisu i ponowne odczytanie
    catenary::suspension entry;
    entry.range_max = 1000; entry.card = 1124; entry.execution = 1;
    entry.has_at = true; entry.at[ 0 ] = 0.687; entry.at[ 1 ] = 5.8; entry.at[ 2 ] = 100.247;
    entry.has_rope = true; entry.rope[ 0 ] = 0.687; entry.rope[ 1 ] = 7.5; entry.rope[ 2 ] = 100.247;
    entry.has_pole = true; entry.pole_type = "1611-11"; entry.pole[ 0 ] = -2.313; entry.pole[ 1 ] = 0.2; entry.pole[ 2 ] = 100.247;
    auto const text { catenary::write_suspension( entry ) };
    check( text == "node 1000 0 none suspension scheme 1124 1 at 0.687 5.800 100.247 rope 0.687 7.500 100.247 pole 1611-11 -2.313 0.200 100.247 endsuspension", "zapis wpisu w skladni pliku sieci" );
    {
        std::vector<std::string> tokens; std::istringstream words { text }; for( std::string w; words >> w; ) { tokens.push_back( w ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "zapis", parsed, problems );
        check( problems.empty() && parsed.entries.size() == 1 && catenary::write_suspension( parsed.entries.front() ) == text, "odczyt zapisanego wpisu daje to samo" );
    }

    // 3. edytor: dodanie, zmiana, próba, usunięcie, zapis
    catenary_scene_clear(); errors.clear(); logs.clear();
    catenary_scene_resolve();   // sceneria wczytana, edytor dokłada wpisy
    auto const before { simulation::State.created.size() };
    auto const index { catenary_scene_add( "td_edytor_test.scm", entry ) };
    auto const first { simulation::State.created.size() - before };
    check( catenary_scene_get( index ) != nullptr && first > 10 && catenary_scene_parts( index ) == first && errors.empty(), "dodane podwieszenie: wysiegnik zlozony od razu" );
    check( catenary_scene_changed() && catenary_scene_new_files().size() == 1, "nowy plik sieci do zapisania i do dolaczenia" );
    // zastrzał 6506 jako opcja (nadpisania ról we wpisie): ten sam wysięgnik z trzema częściami więcej, zapis z "override"
    {
        auto braced { entry };
        braced.overrides = { { "link", "6506-01" }, { "link_clamp", "4760-01" }, { "link_cord_clamp", "4210-02" } };
        catenary::cantilever_result plain, with;
        auto const solved { catenary_scene_probe( entry, plain ) && catenary_scene_probe( braced, with ) };
        auto const written { catenary::write_suspension( braced ) };
        std::printf( "  zastrzal 6506 na 1124-1: czesci %d -> %d\n", static_cast<int>( plain.parts.size() ), static_cast<int>( with.parts.size() ) );
        check( solved && with.parts.size() == plain.parts.size() + 3 && with.find( "link" ) != nullptr && written.find( " override link 6506-01" ) != std::string::npos,
            "zastrzal 6506 dolozony do wysiegnika 1124 przez nadpisania wpisu" );
    }
    // wskaźnik We (2026-11-30, karta 13-2100): model z pkp/wskazniki z teksturą wariantu, obejmy 4210-02 i 4760-01; bez wpisu - bez nich
    {
        auto with { entry };
        with.sign = "we9b";
        with.sign_skin = 2;
        auto const from { simulation::State.created.size() };
        check( catenary_scene_update( index, with ), "wskaznik We: podwieszenie ze wskaznikiem sie sklada" );
        auto plate { false };
        auto clamps { 0 };
        for( auto item { from }; item < simulation::State.created.size(); ++item ) {
            auto const &name { simulation::State.created[ item ].entry };
            if( name.find( " pkp/wskazniki/we9b.t3d pkp/wskazniki/we9_2 " ) != std::string::npos ) { plate = true; }
            if( name.find( "4760-01.t3d" ) != std::string::npos ) { ++clamps; }
        }
        check( plate && clamps == 1 && catenary::write_suspension( with ).find( " sign we9b 2 endsuspension" ) != std::string::npos, "wskaznik We: model z tekstura wariantu 2, uchwyt 4760-01 na ukosniku" );
        check( catenary_scene_update( index, entry ), "wskaznik We: zdjety" );
    }
    // odgromnik 7310 (2026-11-21/22): na słupie 1611-11 model 7310-01 przy szczycie, od strony toru; zapis "arrester <m>" i odczyt
    {
        auto with { entry };
        with.arrester = true;
        with.arrester_drop = 0.25;
        auto const written { catenary::write_suspension( with ) };
        std::vector<std::string> tokens; std::istringstream words { written }; for( std::string w; words >> w; ) { tokens.push_back( w ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "zapis", parsed, problems );
        check( written.find( " arrester 0.25" ) != std::string::npos && problems.empty() && parsed.entries.size() == 1 && parsed.entries.front().arrester
            && std::abs( parsed.entries.front().arrester_drop - 0.25 ) < 1e-9, "odgromnik: zapis i odczyt wpisu" );
        // uchwyt linki na linie nośnej (Jan 2026-12-06): bez zmiany nic nowego w zapisie; ujemny - w przęśle po drugiej stronie
        {
            auto lead { with };
            lead.arrester_lead_at = -2.5;
            auto const text { catenary::write_suspension( lead ) };
            std::vector<std::string> list; std::istringstream in { text }; for( std::string w; in >> w; ) { list.push_back( w ); }
            catenary::suspension_file back; std::vector<std::string> trouble;
            catenary::parse_suspensions( list, "zapis", back, trouble );
            check( written.find( "arrester_lead_at" ) == std::string::npos && text.find( " arrester_lead_at -2.50" ) != std::string::npos && trouble.empty()
                && back.entries.size() == 1 && std::abs( back.entries.front().arrester_lead_at + 2.5 ) < 1e-9, "odgromnik: uchwyt na linie nosnej - zapis i odczyt, ujemny" );
        }
        // 161x wg ceownika (użytkownik 2026-11-22): 1611-11 to C120 - 7310-01, bez tyłu (śruby hakowe w modelu)
        auto const from { simulation::State.created.size() };
        auto ceownik { false }, other { false };
        check( catenary_scene_update( index, with ), "odgromnik: podwieszenie z odgromnikiem sie sklada" );
        for( auto item { from }; item < simulation::State.created.size(); ++item ) {
            auto const &name { simulation::State.created[ item ].entry };
            if( name.find( "7310-01.t3d" ) != std::string::npos ) { ceownik = true; }
            else if( name.find( "7310-" ) != std::string::npos ) { other = true; }
        }
        check( ceownik && false == other, "odgromnik: na 1611-11 (C120) wykonanie 7310-01, bez tylu" );
        // beton 1701: 7310-03 z tyłem 7310-00, przy szczycie (wierzch 8,00 od 2026-12-02, płyta 0,10, niżej o 0,25), od strony toru
        auto concrete { with };
        concrete.pole_type = "1701";
        auto const from2 { simulation::State.created.size() };
        auto const placed { catenary_scene_update( index, concrete ) };
        glm::dvec3 spot {};
        auto found { false }, back { false };
        for( auto item { from2 }; item < simulation::State.created.size(); ++item ) {
            if( simulation::State.created[ item ].entry.find( "7310-03.t3d" ) != std::string::npos ) { spot = simulation::State.created[ item ].position; found = true; }
            if( simulation::State.created[ item ].entry.find( "7310-00.t3d" ) != std::string::npos ) { back = true; }
        }
        std::printf( "  odgromnik 7310-03 na 1701: x %.3f y %.3f z %.3f, tyl %d\n", spot.x, spot.y, spot.z, back ? 1 : 0 );
        check( placed && found && back && std::abs( spot.y - ( 0.2 + 8.00 - 0.10 - 0.25 ) ) < 0.01 && spot.x > -2.313 && std::abs( spot.z - 100.247 ) < 0.01,
            "odgromnik: na betonie przy szczycie slupa, od strony toru, z tylem" );
        // na drugiej stronie słupa (2026-11-22): odgromnik za osią słupa, od toru; zapis i odczyt
        {
            auto away { concrete };
            away.arrester_away = true;
            auto const from3 { simulation::State.created.size() };
            catenary_scene_update( index, away );
            glm::dvec3 turned {};
            auto there { false };
            for( auto item { from3 }; item < simulation::State.created.size(); ++item ) {
                if( simulation::State.created[ item ].entry.find( "7310-03.t3d" ) != std::string::npos ) { turned = simulation::State.created[ item ].position; there = true; }
            }
            auto const text { catenary::write_suspension( away ) };
            std::vector<std::string> words; std::istringstream stream { text }; for( std::string w; stream >> w; ) { words.push_back( w ); }
            catenary::suspension_file again; std::vector<std::string> trouble;
            catenary::parse_suspensions( words, "odgromnik_away", again, trouble, false );
            std::printf( "  odgromnik na drugiej stronie: x %.3f (od toru %.3f), wysokosc %.3f\n", turned.x, spot.x, turned.y );
            check( there && turned.x < -2.313 && std::abs( turned.y - spot.y ) < 0.01 && text.find( " arrester 0.25 arrester_away" ) != std::string::npos
                && trouble.empty() && again.entries.size() == 1 && again.entries.front().arrester_away, "odgromnik: przelozony na druga strone slupa, zapis i odczyt" );
        }
        catenary_scene_update( index, entry );
    }
    // rozbiórka (2026-11-23): bez drutów - bez uchwytów liny i przewodów, odciąg pomocniczy pionowo w dół, wysięgnik przechylny obrócony
    // na zawiasach; sam słup - słup z mocowaniami; zapis i odczyt
    {
        catenary::cantilever_result whole, wires, poles;
        auto stripped { entry };
        stripped.name = "rb1";
        stripped.dismantled = 1;
        auto bare { stripped };
        bare.dismantled = 3;
        auto const ok { catenary_scene_probe( entry, whole ) && catenary_scene_probe( stripped, wires ) && catenary_scene_probe( bare, poles ) };
        auto const has = []( catenary::cantilever_result const &R, char const *Role ) { return R.find( Role ) != nullptr; };
        auto const *steady { wires.find( "steady" ) };
        // rura odciągu wzdłuż którejś osi modelu: kolumna obrotu, która w scenerii wyszła pionowo (jedna z trzech ma |z| ~ 1)
        auto vertical { false };
        if( steady != nullptr ) { for( int column = 0; column < 3; ++column ) { if( std::abs( steady->rotation[ 6 + column ] ) > 0.95 ) { vertical = true; } } }
        auto const *strut0 { whole.find( "strut" ) }, *strut1 { wires.find( "strut" ) };
        auto const turned { strut0 != nullptr && strut1 != nullptr && std::abs( strut0->position[ 0 ] - strut1->position[ 0 ] ) > 1e-3 };
        auto onlypole { true };
        for( auto const &part : poles.parts ) {
            if( part.role != "pole" && part.role != "foundation" && part.role.find( "_mount" ) == std::string::npos && part.role.find( "_back" ) == std::string::npos
             && part.role.find( "_rod" ) == std::string::npos && part.role.find( "_hinge" ) == std::string::npos ) { onlypole = false; }
        }
        auto const text { catenary::write_suspension( stripped ) };
        std::vector<std::string> words; std::istringstream stream { text }; for( std::string w; stream >> w; ) { words.push_back( w ); }
        catenary::suspension_file again; std::vector<std::string> trouble;
        catenary::parse_suspensions( words, "rozbiorka", again, trouble, false );
        std::printf( "  rozbiorka: czesci %zu -> bez drutow %zu, sam slup %zu; odciag pionowo %d, obrocony %d\n", whole.parts.size(), wires.parts.size(), poles.parts.size(), vertical ? 1 : 0, turned ? 1 : 0 );
        check( ok && has( whole, "messenger_clamp" ) && false == has( wires, "messenger_clamp" ) && false == has( wires, "arms" ) && false == has( wires, "cord" )
            && has( wires, "strut" ) && has( wires, "stay" ) && vertical && turned && onlypole && false == has( poles, "strut" )
            && text.find( " dismantled wires" ) != std::string::npos && trouble.empty() && again.entries.size() == 1 && again.entries.front().dismantled == 1,
            "rozbiorka: wysiegnik bez uchwytow drutow, odciag pomocniczy zwisa, obrot na zawiasach, sam slup; zapis i odczyt" );
        // ustawienia słupa (2026-11-24): odciąg pomocniczy zdjęty, izolatory zwisające z mocowań przy zdjętym wysięgniku, obrót ręczny w obie
        // strony; zapis i odczyt
        {
            auto nosteady { stripped };
            nosteady.name = "rb3";
            nosteady.dismantled_steady = 1;
            auto insulators { bare };
            insulators.name = "rb4";
            insulators.dismantled_insulators = 3;
            auto left { stripped }, right { stripped };
            right.name = "rb5";
            left.has_dismantled_turn = right.has_dismantled_turn = true;
            left.dismantled_turn = -40.0;
            right.dismantled_turn = 40.0;
            catenary::cantilever_result a, b, l, r;
            auto const solved { catenary_scene_probe( nosteady, a ) && catenary_scene_probe( insulators, b ) && catenary_scene_probe( left, l ) && catenary_scene_probe( right, r ) };
            auto const hanging = []( catenary::cantilever_placement const *P ) {
                if( P == nullptr ) { return false; }
                for( int column = 0; column < 3; ++column ) { if( std::abs( P->rotation[ 6 + column ] ) > 0.95 ) { return true; } }
                return false; };
            // izolator ukośnika domyślnie odchylony o 30° od pionu (cos 30° = 0,866)
            auto const tilted = []( catenary::cantilever_placement const *P ) {
                if( P == nullptr ) { return false; }
                for( int column = 0; column < 3; ++column ) { if( std::abs( std::abs( P->rotation[ 6 + column ] ) - 0.866 ) < 0.01 ) { return true; } }
                return false; };
            auto const *sl { l.find( "strut" ) }, *sr { r.find( "strut" ) }, *s0 { whole.find( "strut" ) };
            auto const opposite { sl != nullptr && sr != nullptr && s0 != nullptr && ( sl->position[ 0 ] - s0->position[ 0 ] ) * ( sr->position[ 0 ] - s0->position[ 0 ] ) < 0.0 };
            auto const text2 { catenary::write_suspension( left ) + " " + catenary::write_suspension( insulators ) + " " + catenary::write_suspension( nosteady ) };
            std::vector<std::string> words2; std::istringstream stream2 { text2 }; for( std::string w; stream2 >> w; ) { words2.push_back( w ); }
            catenary::suspension_file again2; std::vector<std::string> trouble2;
            catenary::parse_suspensions( words2, "rozbiorka2", again2, trouble2, false );
            for( auto const &t : trouble2 ) { std::printf( "    %s\n", t.c_str() ); }
            std::printf( "  rozbiorka - slup: bez odciagu %d, izolatory zwisaja %d/%d, obrot -40/+40 w przeciwne strony %d\n", a.find( "steady" ) == nullptr ? 1 : 0,
                tilted( b.find( "strut_insulator" ) ) ? 1 : 0, hanging( b.find( "stay_insulator" ) ) ? 1 : 0, opposite ? 1 : 0 );
            check( solved && a.find( "steady" ) == nullptr && a.find( "strut" ) != nullptr && tilted( b.find( "strut_insulator" ) ) && hanging( b.find( "stay_insulator" ) )
                && b.find( "strut" ) == nullptr && opposite && trouble2.empty() && again2.entries.size() == 3 && again2.entries[ 0 ].has_dismantled_turn
                && again2.entries[ 0 ].dismantled_turn == -40.0 && again2.entries[ 1 ].dismantled_insulators == 3 && again2.entries[ 2 ].dismantled_steady == 1,
                "rozbiorka: odciag pomocniczy zdjety, izolatory na mocowaniach, obrot recznie w obie strony; zapis i odczyt" );
        }
        // sama lina nośna (Jan 2026-12-06): wysięgnik jak w budowie albo bez odciągu pomocniczego, uchwyt liny jest; zapis i odczyt
        // stanu łańcucha z wieszakami wyłączonymi
        {
            auto tied { stripped };
            tied.name = "rb8";
            tied.dismantled = 5;
            auto bare { tied };
            bare.dismantled_steady = 1;
            catenary::cantilever_result a, b;
            auto const solved { catenary_scene_probe( tied, a ) && catenary_scene_probe( bare, b ) };
            catenary::chain line;
            line.name = "lm";
            line.power = "none";
            line.dismantled = 5;
            line.dismantled_hangers = false;
            line.suspensions = { "rb8", "rb9" };
            auto const text { catenary::write_suspension( tied ) + " " + catenary::write_chain( line ) };
            std::vector<std::string> words; std::istringstream in { text }; for( std::string w; in >> w; ) { words.push_back( w ); }
            catenary::suspension_file back; std::vector<std::string> trouble;
            catenary::parse_suspensions( words, "lina", back, trouble, false );
            for( auto const &t : trouble ) { std::printf( "    %s\n", t.c_str() ); }
            check( solved && a.find( "messenger_clamp" ) != nullptr && a.find( "steady" ) != nullptr && a.find( "cord_slack" ) != nullptr
                && b.find( "messenger_clamp" ) != nullptr && b.find( "steady" ) == nullptr && b.find( "arms" ) == nullptr && b.find( "cord" ) == nullptr
                && text.find( " dismantled messenger_only" ) != std::string::npos && text.find( " dismantled_hangers off" ) != std::string::npos && trouble.empty()
                && back.entries.size() == 1 && back.entries[ 0 ].dismantled == 5 && back.chains.size() == 1 && back.chains[ 0 ].dismantled == 5
                && false == back.chains[ 0 ].dismantled_hangers,
                "rozbiorka: sama lina nosna - wysiegnik jak w budowie albo bez odciagu, zapis i odczyt (wieszaki wylaczone)" );
        }
        // w budowie (2026-11-24, przerobione 2026-11-28): wysięgnik kompletny (uchwyt liny jest), odciąg pomocniczy zostaje na swoim
        // uchu i jest podciągnięty linką skróconą do minimum do dolnego mocowania uchwytu liny; naddatek linki wisi obok
        {
            auto built { stripped };
            built.name = "rb6";
            built.dismantled = 4;
            catenary::cantilever_result r, normal;
            auto const solved { catenary_scene_probe( built, r ) && catenary_scene_probe( entry, normal ) };
            auto const *steady { r.find( "steady" ) }, *steady0 { normal.find( "steady" ) }, *cord { r.find( "cord" ) }, *cord0 { normal.find( "cord" ) };
            auto const *slack { r.find( "cord_slack" ) }, *clamp { r.find( "messenger_clamp" ) }, *strut { r.find( "strut" ) }, *arms { r.find( "arms_bracket" ) };
            auto eye { false }, shortcord { false }, sameend { false }, lifted { false };
            if( steady != nullptr && steady0 != nullptr && cord != nullptr && cord0 != nullptr && arms != nullptr ) {
                eye = std::abs( steady->position[ 1 ] - steady0->position[ 1 ] ) < 1e-6 && std::abs( steady->position[ 2 ] - steady0->position[ 2 ] ) < 1e-6;
                // linka 4490-00 ma 1 m: skala wzdłuż Z = długość
                shortcord = cord->scale[ 2 ] < 0.25;   // 0,20 m od 2026-12-06 (kausza)
                auto const end = []( catenary::cantilever_placement const &P ) { return std::array<double, 2> { P.position[ 1 ] + P.rotation[ 5 ] * P.scale[ 2 ], P.position[ 2 ] + P.rotation[ 8 ] * P.scale[ 2 ] }; };
                auto const e1 { end( *cord ) }, e0 { end( *cord0 ) };
                // uchwyt liny bez liny wychyla sie w strone linki (2026-11-28) - mocowanie przesuwa sie o centymetr, dwa
                sameend = std::hypot( e1[ 0 ] - e0[ 0 ], e1[ 1 ] - e0[ 1 ] ) < 0.03;
                // ramion (łapek) w budowie nie ma (Jan 2026-12-06) - podciągnięcie po uchwycie ramion na rurze
                lifted = arms->position[ 2 ] > normal.find( "arms_bracket" )->position[ 2 ] + 0.5 && r.find( "arms" ) == nullptr;
            }
            auto const text3 { catenary::write_suspension( built ) };
            std::printf( "  w budowie: ucho na miejscu %d, linka krotka %d, ten sam koniec linki %d, podciagniety %d, naddatek %d\n", eye ? 1 : 0, shortcord ? 1 : 0, sameend ? 1 : 0, lifted ? 1 : 0, slack != nullptr ? 1 : 0 );
            check( solved && clamp != nullptr && strut != nullptr && eye && shortcord && sameend && lifted && slack != nullptr && r.find( "cord_clamp" ) != nullptr
                && text3.find( " dismantled construction" ) != std::string::npos,
                "rozbiorka: w budowie - odciag pomocniczy na swoim uchu, podciagniety krotka linka do dolnego mocowania uchwytu liny, naddatek wisi" );
            // wszystkie karty w budowie (Jan 2026-12-05): obejma 4210 na rurze odciągu pomocniczego, nie za jej końcem; naddatek owinięty
            // wokół rury (kilka odcinków), goły
            auto const *catalog { catenary_scene_catalog() };
            std::size_t tried { 0 }, beyond { 0 }, wrapped { 0 };
            std::string worst;
            for( auto const &[ key, scheme ] : catalog->schemes() ) {
                auto one { built };
                one.card = key.first;
                one.execution = key.second;
                catenary::cantilever_result probe;
                if( false == catenary_scene_probe( one, probe ) ) { continue; }
                auto const *tube { probe.find( "steady" ) };
                auto const *ring { probe.find( "cord_clamp" ) };
                if( tube == nullptr || ring == nullptr || probe.find( "cord_slack" ) == nullptr ) { continue; }
                auto const *part { catalog->part( tube->part ) };
                if( part == nullptr || part->length <= 0.0 ) { continue; }
                ++tried;
                auto const scale { std::max( { tube->scale[ 0 ], tube->scale[ 1 ], tube->scale[ 2 ] } ) };
                auto const on { std::hypot( ring->position[ 1 ] - tube->position[ 1 ], ring->position[ 2 ] - tube->position[ 2 ] ) };
                if( on > part->length * scale - 0.09 ) { ++beyond; worst += " " + std::to_string( key.first ) + "-" + std::to_string( key.second ); }
                if( std::ranges::count_if( probe.parts, []( catenary::cantilever_placement const &P ) { return P.role == "cord_slack"; } ) > 5 ) { ++wrapped; }
            }
            std::printf( "  w budowie, wszystkie karty: z podwiazaniem %zu, obejma za koncem rury %zu%s, owiniete %zu\n", tried, beyond, worst.c_str(), wrapped );
            check( tried > 20 && beyond == 0 && wrapped == tried, "w budowie: obejma 4210 na rurze odciagu pomocniczego (wszystkie karty), naddatek owiniety wokol rury" );
        }
        // kołysanie na wietrze: wysięgnik postawiony w scenie, kamera obok; słaby wiatr - nic, silny - kołysze się i skrzypi, daleko - nic
        auto swinging { stripped };
        swinging.name = "rb2";
        swinging.at[ 2 ] = swinging.rope[ 2 ] = swinging.pole[ 2 ] = 400.0;
        auto const loose { catenary_scene_add( "td_edytor_test.scm", swinging ) };
        glm::dvec3 const camera { 0.0, 5.0, 410.0 };
        mock_placed_parts = 0;
        std::size_t calm { 0 };
        for( int step = 0; step < 50; ++step ) { calm = std::max( calm, catenary_scene_sway( 0.1, camera, glm::dvec3 { 3.0, 0.0, 0.0 } ) ); }
        std::size_t windy { 0 };
        for( int step = 0; step < 300; ++step ) { windy = std::max( windy, catenary_scene_sway( 0.1, camera, glm::dvec3 { 18.0, 0.0, 6.0 } ) ); }
        auto const placed { mock_placed_parts };
        auto const distant { catenary_scene_sway( 0.1, glm::dvec3 { 0.0, 5.0, 2000.0 }, glm::dvec3 { 18.0, 0.0, 6.0 } ) };
        std::printf( "  kolysanie: slaby wiatr %zu, silny %zu (przestawien czesci %d, skrzypniec %d), kamera daleko %zu\n", calm, windy, placed, mock_creaks, distant );
        check( calm == 0 && windy == 1 && placed > 0 && mock_creaks > 0 && distant == 0, "rozbiorka: luzny wysiegnik kolysze sie dopiero przy silnym wietrze, przy kamerze, skrzypi" );
        catenary_scene_remove( loose );
    }
    // teownik z innego wykonania (2026-11-24, „Poprawki z gruntu”): ukośnik 6101 i pręt 4320 wymuszone w parze - składa się bez uwag,
    // sam ukośnik - przechylony do pręta, z uwagą
    {
        auto tee { entry };
        tee.card = 121; tee.execution = 3;
        catenary::cantilever_result pair, single;
        tee.overrides = { { "strut", "6101-04" }, { "stay", "4320-04" } };
        auto const a1 { catenary_scene_probe( tee, pair ) };
        tee.overrides = { { "strut", "6101-04" } };
        auto const a2 { catenary_scene_probe( tee, single ) };
        auto const *strut { pair.find( "strut" ) }, *stay { pair.find( "stay" ) };
        std::printf( "  teownik 6101-04 + 4320-04: uwag %zu; sam 6101-04: uwag %zu\n", pair.warnings.size(), single.warnings.size() );
        check( a1 && a2 && strut != nullptr && strut->part == "6101-04" && stay != nullptr && stay->part == "4320-04" && pair.warnings.empty() && false == single.warnings.empty(),
            "teownik: ukosnik i pret gorny z innego wykonania wymuszone" );
    }
    auto moved { entry };
    moved.pole[ 0 ] = -2.613; moved.card = 1125;   // słup 0,3 m dalej: A o 0,3 m większe, następna karta
    mock_deleted_parts = 0;
    check( catenary_scene_update( index, moved ) && mock_deleted_parts == static_cast<int>( first ) && catenary_scene_parts( index ) > 10, "zmiana: stare czesci usuniete, nowe wstawione" );
    catenary::cantilever_result probe;
    check( catenary_scene_probe( moved, probe ), "proba zlozenia bez wstawiania" );
    {
        // górne mocowanie przesunięte o ±0,3 m (stay_shift): składa się, odciąg dobrany z rodziny, zapis i odczyt
        auto const stayof = []( catenary::cantilever_result const &R ) { auto const *p { R.find( "stay" ) }; return p != nullptr ? p->part : std::string( "-" ); };
        catenary::cantilever_result plain, up, down;
        auto shifted { moved };
        auto const a { catenary_scene_probe( moved, plain ) };
        shifted.stay_shift = 0.30;
        auto const b { catenary_scene_probe( shifted, up ) };
        shifted.stay_shift = -0.30;
        auto const c { catenary_scene_probe( shifted, down ) };
        std::printf( "  odciag: karta %s (uwag %zu), +0,30 %s (uwag %zu), -0,30 %s (uwag %zu)\n", stayof( plain ).c_str(), plain.warnings.size(), stayof( up ).c_str(), up.warnings.size(), stayof( down ).c_str(), down.warnings.size() );
        for( auto const &w : up.warnings ) { std::printf( "    +: %s\n", w.c_str() ); }
        for( auto const &w : down.warnings ) { std::printf( "    -: %s\n", w.c_str() ); }
        auto const mountup { up.values.count( "mount.stay" ) ? up.values.at( "mount.stay" ) : 0.0 }, mountplain { plain.values.count( "mount.stay" ) ? plain.values.at( "mount.stay" ) : 0.0 };
        auto const text { catenary::write_suspension( shifted ) };
        std::vector<std::string> tokens; std::istringstream words { text }; for( std::string w; words >> w; ) { tokens.push_back( w ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "zapis", parsed, problems );
        check( a && b && c && std::abs( mountup - mountplain - 0.30 ) < 0.02 && text.find( " stay_shift -0.300" ) != std::string::npos
            && problems.empty() && parsed.entries.size() == 1 && parsed.entries.front().stay_shift == -0.30, "gorne mocowanie +-0,30 m (stay_shift): sklada sie, zapis i odczyt" );
    }
    {
        // dolne mocowanie przesunięte (strut_shift) i obrót ręczny (turn_by_hand): składa się, zapis i odczyt
        auto const strutof = []( catenary::cantilever_result const &R ) { auto const *p { R.find( "strut" ) }; return p != nullptr ? p->part : std::string( "-" ); };
        catenary::cantilever_result plain, down, turned;
        auto shifted { moved };
        auto const a { catenary_scene_probe( moved, plain ) };
        shifted.strut_shift = -0.30;
        auto const b { catenary_scene_probe( shifted, down ) };
        std::printf( "  ukosnik: karta %s (uwag %zu), -0,30 %s (uwag %zu)\n", strutof( plain ).c_str(), plain.warnings.size(), strutof( down ).c_str(), down.warnings.size() );
        for( auto const &w : down.warnings ) { std::printf( "    -: %s\n", w.c_str() ); }
        auto const mountdown { down.values.count( "mount.strut" ) ? down.values.at( "mount.strut" ) : 0.0 }, mountplain { plain.values.count( "mount.strut" ) ? plain.values.at( "mount.strut" ) : 0.0 };
        auto turn { moved };
        turn.turn_by_hand = 10.0;
        auto const c { catenary_scene_probe( turn, turned ) };
        auto const *before { plain.find( "messenger_clamp" ) }, *after { turned.find( "messenger_clamp" ) };
        auto const *hinge { plain.find( "strut_hinge" ) };
        auto const expected { hinge != nullptr && before != nullptr ? ( hinge->position[ 1 ] - before->position[ 1 ] ) * std::sin( 10.0 * 3.14159265358979323846 / 180.0 ) : -1.0 };
        auto const moved10 { before != nullptr && after != nullptr ? after->position[ 0 ] - before->position[ 0 ] : 0.0 };
        std::printf( "  obrot reczny 10 st.: uchwyt liny przesuniety o %.3f m (oczekiwane %.3f), strut_mount %.3f -> %.3f\n", moved10, expected, mountplain, mountdown );
        shifted.turn_by_hand = 10.0;
        auto const text { catenary::write_suspension( shifted ) };
        std::vector<std::string> tokens; std::istringstream words { text }; for( std::string w; words >> w; ) { tokens.push_back( w ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "zapis", parsed, problems );
        check( a && b && c && std::abs( mountplain - mountdown - 0.30 ) < 0.02 && std::abs( moved10 - expected ) < 0.01
            && text.find( " strut_shift -0.300" ) != std::string::npos && text.find( " turn_by_hand 10.00" ) != std::string::npos
            && problems.empty() && parsed.entries.size() == 1 && parsed.entries.front().strut_shift == -0.30 && parsed.entries.front().turn_by_hand == 10.0,
            "dolne mocowanie -0,30 m (strut_shift) i obrot reczny 10 st. (turn_by_hand): sklada sie, zapis i odczyt" );
    }
    {
        // izolator podmieniony ręcznie w roli (override): rura dobierana jak przy zestawie 25 kV
        auto const partof = []( catenary::cantilever_result const &R, char const *Role ) { auto const *p { R.find( Role ) }; return p != nullptr ? p->part : std::string( "-" ); };
        catenary::cantilever_result plain, swapped;
        auto changed { moved };
        changed.overrides.emplace_back( "strut_insulator", "7100-25" );
        auto const a { catenary_scene_probe( moved, plain ) }, b { catenary_scene_probe( changed, swapped ) };
        std::printf( "  izolator ukosnika recznie 7100-25: ukosnik %s -> %s, izolator %s, uwag %zu\n", partof( plain, "strut" ).c_str(), partof( swapped, "strut" ).c_str(), partof( swapped, "strut_insulator" ).c_str(), swapped.warnings.size() );
        for( auto const &w : swapped.warnings ) { std::printf( "    %s\n", w.c_str() ); }
        check( a && b && partof( swapped, "strut_insulator" ) == "7100-25", "izolator podmieniony recznie (override strut_insulator 7100-25): sklada sie" );
    }
    {
        auto const sets { catenary_scene_insulator_sets() };
        check( sets.size() == 2 && sets[ 0 ] == "25" && sets[ 1 ] == "cro", "zestawy izolatorow do wyboru z katalogu: 25 i cro (bez zwyklego -01)" );
    }
    auto wrong { moved }; wrong.card = 9999;
    check( false == catenary_scene_probe( wrong, probe ) && false == probe.warnings.empty() && errors.empty(), "proba z karta spoza katalogu: przyczyna w wyniku, nie w logu" );
    std::string message;
    check( catenary_scene_save( message ) && false == catenary_scene_changed(), "zapis pliku sieci" );
    {
        std::ifstream saved { "tests/catenary/td_edytor_test.scm", std::ios::binary };
        std::string content { std::istreambuf_iterator<char>( saved ), std::istreambuf_iterator<char>() };
        check( content.find( "scheme 1125 1" ) != std::string::npos && content.find( "pole 1611-11 -2.613" ) != std::string::npos && content.find( "\r\n" ) != std::string::npos, "w pliku zmieniony wpis, CRLF" );
    }
    mock_deleted_parts = 0;
    auto const parts { catenary_scene_parts( index ) };
    catenary_scene_remove( index );
    check( catenary_scene_get( index ) == nullptr && mock_deleted_parts == static_cast<int>( parts ) && catenary_scene_changed(), "usuniecie: czesci znikaja" );
    catenary_scene_save( message );
    {
        std::ifstream saved { "tests/catenary/td_edytor_test.scm", std::ios::binary };
        std::string content { std::istreambuf_iterator<char>( saved ), std::istreambuf_iterator<char>() };
        check( content.find( "suspension" ) == std::string::npos && content.find( "zalozony w edytorze" ) != std::string::npos, "po usunieciu plik bez wpisow, naglowek zostaje" );
    }
    std::remove( "tests/catenary/td_edytor_test.scm" );

    // 4. łańcuch: zapis i odczyt wpisu
    {
        catenary::chain line;
        line.name = "l1"; line.power = "pwr01"; line.voltage = 3500; line.type = "YwsC120-2C"; line.state = 2;
        line.suspensions = { "s0001", "s0002", "s0003" };
        line.shared = { { "s0002", true }, { "start", false } };   // bieżnia wspólna ręcznie (rozjazdy)
        auto const written { catenary::write_chain( line ) };
        check( written.find( " shared s0002 on shared start off" ) != std::string::npos, "lancuch: bieznia wspolna recznie (shared) w zapisie" );
        std::vector<std::string> tokens;
        for( auto const &item : { entry } ) { (void)item; }
        auto a { entry }, b { entry }, c { entry };
        a.name = "s0001"; b.name = "s0002"; c.name = "s0003";
        b.at[ 2 ] = b.rope[ 2 ] = b.pole[ 2 ] = 160.0; b.at[ 0 ] = b.rope[ 0 ] = 0.087;
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 220.0;
        std::string text { catenary::write_suspension( a ) + "\n" + catenary::write_suspension( b ) + "\n" + catenary::write_suspension( c ) + "\n" + written + "\n" };
        std::istringstream words { text };
        for( std::string word; words >> word; ) { tokens.push_back( word ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "lancuch", parsed, problems );
        check( problems.empty() && parsed.chains.size() == 1 && catenary::write_chain( parsed.chains.front() ) == written, "lancuch: zapis i odczyt daja to samo" );
        auto broken { line }; broken.suspensions = { "s0001", "nie_ma" };
        std::vector<std::string> tokens2;
        std::istringstream words2 { catenary::write_suspension( a ) + "\n" + catenary::write_chain( broken ) };
        for( std::string word; words2 >> word; ) { tokens2.push_back( word ); }
        catenary::suspension_file parsed2; problems.clear();
        catenary::parse_suspensions( tokens2, "lancuch", parsed2, problems );
        check( parsed2.chains.empty() && problems.size() == 1, "lancuch z brakujacym podwieszeniem odrzucony z komunikatem" );

        // wczytanie pliku z łańcuchem: przęsła powstają od razu
        { std::ofstream out { "tests/catenary/td_lancuch_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear(); mock_deleted_spans = 0;
        cParser directive( "td_lancuch_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        check( catenary_chain_size() == 1 && mock_span_bodies.size() == 2 && mock_span_names.front() == "l1_1" && mock_span_names.back() == "l1_2", "wczytany lancuch: dwa przesla l1_1, l1_2" );
        check( mock_span_bodies.front().find( "pwr01 3500.0 4500.0 0.0100 cu 3.00 2" ) == 0 && mock_span_bodies.front().find( "type YwsC120-2C endtraction" ) != std::string::npos
            && mock_span_bodies.front().find( "0.687 5.800 100.247\n0.087 5.800 160.000\n0.687 7.500 100.247\n0.087 7.500 160.000" ) != std::string::npos, "przeslo: zasilanie, stan, punkty drutu i liny, typ" );
        // przesunięcie środkowego słupa: dwa przęsła przy nim od nowa
        mock_span_bodies.clear(); mock_reloaded_spans = 0;
        auto moved2 { *catenary_scene_get( 1 ) };
        moved2.at[ 0 ] = moved2.rope[ 0 ] = -0.3;
        catenary_scene_update( 1, moved2 );
        check( mock_deleted_spans + mock_reloaded_spans == 2 && mock_span_bodies.size() == 2 && mock_span_bodies.front().find( "-0.300 5.800 160.000" ) != std::string::npos, "przesuniety slup: oba przesla przy nim od nowa (w miejscu albo usuniete)" );
        std::size_t position { 0 };
        check( catenary_chain_of( 1, position ) == 0 && position == 1 && catenary_chain_members( 0 ).size() == 3, "slup w lancuchu: miejsce 2 z 3" );
        // zmiana typu całego łańcucha jednym wpisem
        mock_span_bodies.clear();
        auto changed { *catenary_chain_get( 0 ) };
        changed.type = "C120-2C"; changed.material = "al"; changed.state = 0;
        catenary_chain_update( 0, changed );
        check( mock_span_bodies.size() == 2 && mock_span_bodies.back().find( " al 3.00 0" ) != std::string::npos && mock_span_bodies.back().find( "type C120-2C" ) != std::string::npos, "typ, material i stan calego lancucha jednym wpisem" );
        // usunięcie środkowego: łańcuch łączy sąsiednie
        mock_span_bodies.clear();
        catenary_scene_remove( 1 );
        check( catenary_chain_get( 0 ) != nullptr && catenary_chain_get( 0 )->suspensions.size() == 2 && mock_span_bodies.size() == 1 && mock_span_bodies.front().find( "0.687 5.800 220.000" ) != std::string::npos, "usuniety slup: lancuch przez sasiednie" );
        check( catenary_scene_new_name( "td_lancuch_test.scm" ) == "s0002" && catenary_scene_new_chain_name( "td_lancuch_test.scm" ) == "td_lancuch_test_l1", "nowe nazwy: pierwsza wolna" );
        catenary_scene_save( message );
        std::ifstream saved { "tests/catenary/td_lancuch_test.scm", std::ios::binary };
        std::string content { std::istreambuf_iterator<char>( saved ), std::istreambuf_iterator<char>() };
        check( content.find( "chain power pwr01" ) != std::string::npos && content.find( "suspensions s0001 s0003 endchain" ) != std::string::npos, "zapis: lancuch z nowa lista" );
        std::remove( "tests/catenary/td_lancuch_test.scm" );
        // linka V wysięgu pomocniczego (128x, Jan 2026-12-04): jedna linka - uchwyty 5440 na linie, 3 kausze 6301 i 3 złączki 6311
        {
            catenary::chain vline;
            vline.name = "v1"; vline.power = "pwr01"; vline.voltage = 3500; vline.type = "C120-2C"; vline.suspensions = { "v0001", "v0002", "v0003" };
            auto va { entry }, vb { entry }, vc { entry };
            va.name = "v0001"; vb.name = "v0002"; vc.name = "v0003";
            for( auto *one : { &va, &vb, &vc } ) { one->card = 1281; one->execution = 3; }
            vc.card = 931; vc.execution = 1;    // odciąg linowy 9832-2: kausze 6305 na obu końcach
            vb.card = 1061; vb.execution = 1;   // 106x: dwa ramiona, z każdego linka pionowo do liny nośnej (uchwyt 5440)
            vb.at[ 2 ] = vb.rope[ 2 ] = vb.pole[ 2 ] = 160.0;
            vc.at[ 2 ] = vc.rope[ 2 ] = vc.pole[ 2 ] = 220.0;
            { std::ofstream out { "tests/catenary/td_vee_test.scm", std::ios::binary };
              out << catenary::write_suspension( va ) << "\n" << catenary::write_suspension( vb ) << "\n" << catenary::write_suspension( vc ) << "\n" << catenary::write_chain( vline ) << "\n"; }
            catenary_scene_clear(); errors.clear();
            auto const from { simulation::State.created.size() };
            cParser vdirective( "td_vee_test.scm endcatenary" );
            catenary_scene_load( vdirective );
            catenary_scene_resolve();
            std::map<std::string, int> counts;
            for( auto item { from }; item < simulation::State.created.size(); ++item ) {
                auto const &name { simulation::State.created[ item ].entry };
                for( auto const *part : { "5440-07.t3d", "6301-01.t3d", "6311-01.t3d", "4490-00.t3d", "6305-01.t3d", "9832-02.t3d", "5290-01.t3d" } ) { if( name.find( part ) != std::string::npos ) { ++counts[ part ]; } }
            }
            std::printf( "  linka V: 5440 %d, 6301 %d, 6311 %d, 4490 %d; 6305 %d, 9832 %d\n", counts[ "5440-07.t3d" ], counts[ "6301-01.t3d" ], counts[ "6311-01.t3d" ],
                counts[ "4490-00.t3d" ], counts[ "6305-01.t3d" ], counts[ "9832-02.t3d" ] );
            // 1281: 2 uchwyty, 3 kausze, 3 złączki; 1061: 2 uchwyty (linka z każdego ramienia), 2 x 2 kausze i złączki na linkach ramion i 2 na lince
            // od głowicy do uchwytu liny
            check( counts[ "5440-07.t3d" ] == 4 && counts[ "6301-01.t3d" ] == 9 && counts[ "6311-01.t3d" ] == 9 && counts[ "4490-00.t3d" ] == 0,
                "linka V (1281) i linki ramion (1061): uchwyty 5440-7 na linie, kausze 6301 i zlaczki 6311, bez modelu linki" );
            check( counts[ "6305-01.t3d" ] == 2 && counts[ "5290-01.t3d" ] == 4 && counts[ "9832-02.t3d" ] == 0, "odciag linowy 9832-2 (0931): kausze 6305 i po dwa sciski 5290 na obu koncach, lina jako bryla" );
            catenary_scene_clear();
            std::remove( "tests/catenary/td_vee_test.scm" );
        }
    }
    // 5. bramka: zapis, odczyt, słupy i dźwigar w scenerii
    {
        catenary::gantry line;
        line.name = "b1"; line.beam = "E100"; line.side = -1; line.high = true;
        line.masts[ 0 ] = "3031-1"; line.masts[ 1 ] = "3032-1";
        line.points[ 0 ][ 0 ] = 0.0; line.points[ 0 ][ 1 ] = 0.2; line.points[ 0 ][ 2 ] = 50.0;
        line.points[ 1 ][ 0 ] = 9.992; line.points[ 1 ][ 1 ] = 0.2; line.points[ 1 ][ 2 ] = 50.0;
        auto const written { catenary::write_gantry( line ) };
        std::vector<std::string> tokens; std::istringstream words { written };
        for( std::string word; words >> word; ) { tokens.push_back( word ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "bramka", parsed, problems );
        check( problems.empty() && parsed.gantries.size() == 1 && catenary::write_gantry( parsed.gantries.front() ) == written, "bramka: zapis i odczyt daja to samo" );
        catenary_scene_clear(); catenary_scene_resolve(); errors.clear();
        auto const before { simulation::State.created.size() };
        auto const index { catenary_gantry_add( "td_bramka_test.scm", line ) };
        auto const &created { simulation::State.created };
        auto good { catenary_gantry_parts( index ) == 3 && created.size() == before + 3 && errors.empty() };
        if( good ) {
            auto const &mastb { created[ before + 1 ] };
            auto const &beam { created[ before + 2 ] };
            good = std::abs( mastb.position.x - 9.992 ) < 1e-6 && std::abs( mastb.position.z - 50.0 ) < 1e-6 && mastb.entry.find( "slupy/3032-1.t3d" ) != std::string::npos
                && std::abs( beam.position.y - ( 0.2 + 7.75 ) ) < 1e-6 && std::abs( beam.position.x - 0.121 ) < 1e-6 && std::abs( beam.position.z - 50.0 ) < 1e-6 && beam.entry.find( "dzwigary/10m.t3d" ) != std::string::npos;
            std::printf( "  %s @ %.3f %.3f %.3f\n", beam.entry.c_str(), beam.position.x, beam.position.y, beam.position.z );
        }
        check( good, "bramka: slupy w punktach, dzwigar od sciany pierwszego slupa (offset wzdluz dzwigara), na przeswicie gornym" );
        // kotwienie na nodze bramki: uchwyty na ceowniku bliższym kotwionemu przęsłu (½ "length" masztu wzdłuż toru), nie w osi nogi
        {
            catenary::anchor leg;
            leg.name = "kb1"; leg.device = "0461"; leg.gantry = "b1"; leg.mast = 0;
            leg.toward[ 0 ] = 1.5; leg.toward[ 1 ] = 5.8; leg.toward[ 2 ] = 10.0;
            auto const first { simulation::State.created.size() };
            auto const ia { catenary_anchor_add( "td_bramka_test.scm", leg ) };
            auto const &made { simulation::State.created };
            int clamps { 0 };
            auto ok { catenary_anchor_parts( ia ) > 0 };
            for( auto k { first }; ok && k < made.size(); ++k ) {
                if( made[ k ].entry.find( "4520" ) == std::string::npos && made[ k ].entry.find( "4560" ) == std::string::npos ) { continue; }
                ++clamps;
                auto const dz { made[ k ].position.z - 50.0 };
                std::printf( "  %s @ %.3f %.3f %.3f\n", made[ k ].entry.c_str(), made[ k ].position.x, made[ k ].position.y, made[ k ].position.z );
                ok = std::abs( made[ k ].position.x ) < 0.2 && dz < -0.2 && dz > -0.45;
            }
            check( ok && clamps > 0, "kotwienie na nodze bramki: uchwyty na ceowniku od strony kotwienia (0,30 m od osi wzdluz toru)" );
            catenary_anchor_remove( ia );
        }
        // zwis 4850 na dźwigarze jako "pływający słup"
        catenary::suspension drop;
        drop.card = 1112; drop.execution = 1; drop.range_max = 1000;
        drop.has_at = true; drop.at[ 0 ] = 4.0; drop.at[ 1 ] = 5.8; drop.at[ 2 ] = 50.1;
        drop.has_rope = true; drop.rope[ 0 ] = 4.0; drop.rope[ 1 ] = 7.5; drop.rope[ 2 ] = 50.1;
        drop.has_pole = true; drop.pole_type = "4850-3"; drop.pole[ 0 ] = 2.0; drop.pole[ 1 ] = 0.2 + 7.75; drop.pole[ 2 ] = 50.1;
        catenary::cantilever_result probe;
        auto const assembled { catenary_scene_probe( drop, probe ) };
        for( auto const &warning : probe.warnings ) { std::printf( "  uwaga: %s\n", warning.c_str() ); }
        check( assembled, "wysiegnik na zwisie 4850-3 sklada sie" );
        // wysięgnik wprost na słupie bramki (mocowania wyk. 04): słupa nie stawia (stawia go bramka), mocowania pod dźwigarem
        // na poziomie tej bramki (górny: 7,75 - 0,15 nad główką szyny)
        {
            auto const *catalog { catenary_scene_catalog() };
            auto const *mast { catalog != nullptr ? catalog->pole( "3031-1" ) : nullptr };
            auto good { mast != nullptr && mast->gantry && mast->strut == "4610-04" };
            if( good ) {
                catenary::suspension onmast;
                double const reach { 2.0 };
                auto const *scheme { catalog->scheme_for_reach( 1110, 1, reach ) };
                good = scheme != nullptr;
                if( good ) {
                    onmast.card = scheme->card; onmast.execution = 1; onmast.range_max = 1000;
                    auto const wirex { 0.5 * mast->depth( 0.0 ) + reach };
                    onmast.has_at = true; onmast.at[ 0 ] = wirex; onmast.at[ 1 ] = 0.2 + 5.6; onmast.at[ 2 ] = 50.0;
                    onmast.has_rope = true; onmast.rope[ 0 ] = wirex; onmast.rope[ 1 ] = 0.2 + 5.6 + scheme->height; onmast.rope[ 2 ] = 50.0;
                    onmast.has_pole = true; onmast.pole_type = "3031-1"; onmast.pole[ 0 ] = 0.0; onmast.pole[ 1 ] = 0.2; onmast.pole[ 2 ] = 50.0;
                    catenary::cantilever_result probe;
                    good = catenary_scene_probe( onmast, probe );
                    for( auto const &warning : probe.warnings ) { std::printf( "  uwaga (slup bramki): %s\n", warning.c_str() ); }
                    good = good && probe.find( "pole" ) == nullptr && probe.find( "strut_mount" ) != nullptr;
                    auto const stay { probe.values.find( "mount.stay" ) };
                    if( stay != probe.values.end() ) {
                        std::printf( "  karta %d, os srub mocowania odciagu %.3f m nad glowka szyny (dzwigar gorny 7,75)\n", scheme->card, stay->second );
                        good = good && stay->second <= 7.75 - 0.15 + 1e-6;
                    }
                    for( auto const &warning : probe.warnings ) { if( warning.find( "above the highest mount" ) != std::string::npos ) { good = false; } }
                    // edycja postawionego: inny odsuw - podwieszenie składa się od nowa (zgłoszenie 2026-10-22: "nic się nie dzieje")
                    auto const placed { catenary_scene_add( "td_edytor_test.scm", onmast ) };
                    auto const partsbefore { catenary_scene_parts( placed ) };
                    auto edited { onmast };
                    edited.at[ 0 ] -= 0.2; edited.rope[ 0 ] -= 0.2;
                    auto const deletedbefore { mock_deleted_parts };
                    auto const updated { catenary_scene_update( placed, edited ) };
                    std::printf( "  edycja na slupie bramki: czesci %zu -> %zu, usuniete %d, at %.2f\n", partsbefore, catenary_scene_parts( placed ), mock_deleted_parts - deletedbefore, catenary_scene_get( placed )->at[ 0 ] );
                    good = good && updated && partsbefore > 0 && catenary_scene_parts( placed ) > 0 && mock_deleted_parts - deletedbefore == static_cast<int>( partsbefore );
                    catenary_scene_remove( placed );
                }
            }
            check( good, "wysiegnik na slupie bramki 3031-1: bez modelu slupa, mocowania z wyk. 04 pod dzwigarem" );
        }
        {
            // półbramka 1901 (słup z dźwigarem w jednym modelu): jeden model, dźwigar od osi słupa na Hk, zwisy 4840; przy dźwigarze
            // skośnym do toru o 5° zwis równo z dźwigarem (pole.turn)
            auto const angle { 5.0 * 3.14159265358979323846 / 180.0 };
            catenary::gantry semi;
            semi.name = "pb1"; semi.beam = "polbramka_1901_10m"; semi.masts[ 0 ] = "polbramka_1901_10m";
            semi.points[ 0 ][ 0 ] = 0.0; semi.points[ 0 ][ 1 ] = 0.2; semi.points[ 0 ][ 2 ] = 80.0;
            semi.points[ 1 ][ 0 ] = 10.0 * std::cos( angle ); semi.points[ 1 ][ 1 ] = 0.2; semi.points[ 1 ][ 2 ] = 80.0 + 10.0 * std::sin( angle );
            errors.clear();
            auto const before { simulation::State.created.size() };
            auto const index { catenary_gantry_add( "td_bramka_test.scm", semi ) };
            auto good { catenary_gantry_parts( index ) == 1 && simulation::State.created.size() == before + 1 && errors.empty()
                && simulation::State.created[ before ].entry.find( "polbramki/polbramka_1901-01_10m.t3d" ) != std::string::npos };   // stara nazwa - głowica 01 (Jan 2026-12-01)
            for( auto const &e : errors ) { std::printf( "  blad: %s\n", e.c_str() ); }
            catenary::suspension drop;
            drop.card = 1112; drop.execution = 1; drop.range_max = 1000;
            glm::dvec3 const pole { 6.0 * std::cos( angle ), 0.2 + 7.835, 80.0 + 6.0 * std::sin( angle ) };
            drop.has_at = true; drop.at[ 0 ] = pole.x + 2.0; drop.at[ 1 ] = 0.2 + 5.6; drop.at[ 2 ] = pole.z;
            drop.has_rope = true; drop.rope[ 0 ] = pole.x + 2.0; drop.rope[ 1 ] = 0.2 + 5.6 + 1.7; drop.rope[ 2 ] = pole.z;
            drop.has_pole = true; drop.pole_type = "4840-3"; drop.pole[ 0 ] = pole.x; drop.pole[ 1 ] = pole.y; drop.pole[ 2 ] = pole.z;
            catenary::cantilever_result probe;
            auto const assembled { catenary_scene_probe( drop, probe ) };
            for( auto const &warning : probe.warnings ) { std::printf( "  uwaga (zwis 4840): %s\n", warning.c_str() ); }
            auto const turn { probe.values.count( "pole.turn" ) ? probe.values.at( "pole.turn" ) : 0.0 };
            std::printf( "  polbramka: zwis 4840-3 obrocony o %.2f st.\n", turn );
            good = good && assembled && std::abs( std::abs( turn ) - 5.0 ) < 0.01;
            // ESN-544 też pasuje do 1901 (Jan 2026-10-30)
            if( auto const *catalog { catenary_scene_catalog() }; catalog != nullptr ) {
                auto const *beam { catalog->beam( "polbramka_1901_10m" ) };
                good = good && beam != nullptr && catenary::cantilever_catalog::drop_fits( *beam, "ESN-544" ) && catenary::cantilever_catalog::drop_fits( *beam, "4840" )
                    && false == catenary::cantilever_catalog::drop_fits( *beam, "4850" ) && catalog->drops_interchangeable( "4840", "ESN-544" );
            }
            catenary_gantry_remove( index );
            check( good, "polbramka 1901: jeden model, zwis 4840 na Hk, przy skosie 5 st. zwis rowno z dzwigarem" );
        }
        // bramka wieloprzęsłowa: dwa przęsła na wspólnym słupie przelotowym - słup stawia tylko pierwsze; po usunięciu
        // pierwszego przęsła stawia go drugie
        {
            catenary::gantry a;
            a.name = "w1"; a.beam = "E100"; a.side = 1; a.high = false;
            a.masts[ 0 ] = "3031-1"; a.masts[ 1 ] = "3031-1";
            a.points[ 0 ][ 0 ] = 0.0; a.points[ 0 ][ 1 ] = 0.2; a.points[ 0 ][ 2 ] = 80.0;
            a.points[ 1 ][ 0 ] = 10.042; a.points[ 1 ][ 1 ] = 0.2; a.points[ 1 ][ 2 ] = 80.0;
            auto b { a };
            b.name = "w2"; b.masts[ 1 ] = "3032-1";
            b.points[ 0 ][ 0 ] = 10.042; b.points[ 1 ][ 0 ] = 20.034;
            errors.clear();
            auto const ia { catenary_gantry_add( "td_bramka_test.scm", a ) };
            auto const ib { catenary_gantry_add( "td_bramka_test.scm", b ) };
            auto good { catenary_gantry_parts( ia ) == 3 && catenary_gantry_parts( ib ) == 2 && errors.empty() };
            catenary_gantry_remove( ia );
            good = good && catenary_gantry_parts( ia ) == 0 && catenary_gantry_parts( ib ) == 3;
            catenary_gantry_update( ia, a );
            good = good && catenary_gantry_parts( ia ) == 3 && catenary_gantry_parts( ib ) == 2;
            // słup końcowy z dźwigarami z obu stron: błąd w logu
            auto c { b };
            c.name = "w3"; c.masts[ 0 ] = "3032-1"; c.points[ 0 ][ 0 ] = 20.034; c.points[ 1 ][ 0 ] = 29.976;
            errors.clear();
            catenary_gantry_add( "td_bramka_test.scm", c );
            good = good && false == errors.empty();
            for( auto const &line : errors ) { std::printf( "  (oczekiwany) %s\n", line.c_str() ); }
            errors.clear();
            check( good, "bramka wieloprzeslowa: wspolny slup przelotowy stawiany raz, po usunieciu przesla przejmuje go sasiednie" );
            // pojedynczy element dźwigara (3021) na wolnej stronie słupa przelotowego pierwszego przęsła: tylko dźwigar
            catenary::gantry single { a };
            single.name = "w4"; single.beam = "3021"; single.masts[ 1 ].clear();
            single.points[ 1 ][ 0 ] = -5.0; single.points[ 1 ][ 1 ] = 0.2; single.points[ 1 ][ 2 ] = 80.0;
            auto const written { catenary::write_gantry( single ) };
            std::vector<std::string> tokens; std::istringstream words { written };
            for( std::string word; words >> word; ) { tokens.push_back( word ); }
            catenary::suspension_file parsed; std::vector<std::string> problems;
            catenary::parse_suspensions( tokens, "element", parsed, problems );
            auto singlegood { problems.empty() && parsed.gantries.size() == 1 && parsed.gantries.front().masts[ 1 ].empty() && written.find( " tip " ) != std::string::npos };
            errors.clear();
            auto const is { catenary_gantry_add( "td_bramka_test.scm", single ) };
            singlegood = singlegood && catenary_gantry_parts( is ) == 1 && errors.empty();
            double from[ 3 ], to[ 3 ];
            auto const *catalog { catenary_scene_catalog() };
            gantry_beam_ends( single, *catalog->mast( "3031-1" ), nullptr, catalog->beam( "3021" )->span, from, to );
            singlegood = singlegood && std::abs( from[ 0 ] + 0.121 ) < 1e-6 && std::abs( to[ 0 ] + 0.121 + 7.1 ) < 1e-6 && std::abs( from[ 1 ] - ( 0.2 + 7.35 ) ) < 1e-6;
            for( auto const &line : errors ) { std::printf( "  %s\n", line.c_str() ); }
            check( singlegood, "pojedynczy element 3021 na slupie przelotowym: zapis z tip, sam dzwigar (slup stawia przeslo), 7,1 m od sciany slupa" );
        }
    }
    std::vector<double> middlewires;
    // 6a. kotwienie środkowe przy środkowym z trzech podwieszeń: części na słupach sąsiednich, lina z V w obu przęsłach,
    // kotwienie ciężarowe na końcu liczy odległość od niego
    {
        auto a { entry }, b { entry }, c { entry };
        a.name = "m1"; b.name = "m2"; c.name = "m3";
        b.at[ 2 ] = b.rope[ 2 ] = b.pole[ 2 ] = 160.247;
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 220.247;
        catenary::anchor anchor;
        anchor.name = "km"; anchor.network = "C120-2C"; anchor.pole_type = "1611-11";
        anchor.pole[ 0 ] = -2.4; anchor.pole[ 1 ] = 0.2; anchor.pole[ 2 ] = 244.0;
        anchor.toward[ 0 ] = c.at[ 0 ]; anchor.toward[ 1 ] = c.at[ 1 ]; anchor.toward[ 2 ] = c.at[ 2 ];
        anchor.distance = 700.0;
        catenary::chain line;
        line.name = "lm"; line.power = "pwr01"; line.type = "C120-2C"; line.anchor_end = "km"; line.middle = "m2";
        line.suspensions = { "m1", "m2", "m3" };
        auto const written { catenary::write_chain( line ) };
        std::string text { catenary::write_suspension( a ) + "\n" + catenary::write_suspension( b ) + "\n" + catenary::write_suspension( c ) + "\n"
            + catenary::write_anchor( anchor ) + "\n" + written + "\n" };
        { std::ofstream out { "tests/catenary/td_srodek_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear(); mock_deleted_spans = 0;
        Global.AirTemperature = 10.f;
        simulation::State.created.clear();
        mock_span_types = true;
        cParser directive( "td_srodek_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        mock_span_types = false;
        std::size_t parts { 0 }, triangles { 0 };
        auto const built { catenary_chain_middle( 0, parts, triangles ) };
        auto const *anchored { catenary_anchor_result( 0 ) };
        double b0, s0;
        std::printf( "  kotwienie srodkowe: czesci %d, trojkaty %d, bledy %d; kotwienie ciezarowe b %.2f\n", static_cast<int>( parts ), static_cast<int>( triangles ), static_cast<int>( errors.size() ), anchored != nullptr ? anchored->b : 0.0 );
        for( auto const &error : errors ) { std::printf( "    %s\n", error.c_str() ); }
        (void)b0; (void)s0;
        // uchwyty równoległe 5560 / 5570 (zero modelu na początku uchwytu) i 6410: na linie nośnej przy środkowym (z = 160,25 +-1 m)
        // i na końcach V (połowa przęsła +-1,5 m), 6410 w połowie przęsła
        {
            std::vector<double> clampz;
            std::vector<double> bottomz;
            middlewires.clear();
            for( auto const &made : simulation::State.created ) {
                if( made.entry.find( "5570-01" ) != std::string::npos || made.entry.find( "5560-01" ) != std::string::npos ) { clampz.push_back( made.position.z ); }
                if( made.entry.find( "6410-05" ) != std::string::npos ) { bottomz.push_back( made.position.z ); }
                if( made.entry.find( "6410-05" ) != std::string::npos ) { middlewires.push_back( made.position.x ); }
            }
            std::ranges::sort( clampz );
            std::ranges::sort( bottomz );
            std::printf( "  uchwyty liny kotwienia srodkowego z:" );
            for( auto const z : clampz ) { std::printf( " %.2f", z ); }
            std::printf( "; 6410 z:" );
            for( auto const z : bottomz ) { std::printf( " %.2f", z ); }
            std::printf( "\n" );
        }
        // 6410 w jednym przęśle na przewodzie 1, w drugim na przewodzie 2 (C120-2C: 8 cm), ostatnie złożenie (po przęsłach)
        auto const apart { middlewires.size() >= 2 ? std::abs( middlewires[ middlewires.size() - 1 ] - middlewires[ middlewires.size() - 2 ] ) : 0.0 };
        std::printf( "  6410 na roznych przewodach: %.3f m\n", apart );
        check( written.find( " middle m2" ) != std::string::npos && built && parts >= 2 * 6 && triangles > 200 && errors.empty() && std::abs( apart - 0.08 ) < 0.01,
            "kotwienie srodkowe: zapis w lancuchu, na obu slupach 4430 z uchwytami i izolatorem, lina z V w obu przeslach, 6410 na przewodzie 1 i 2" );
        // odległość kotwienia ciężarowego od środkowego: 60 + 23,8 m zamiast 700 - rolka bliżej tablicy +10 °C (bez zmian), przy mrozie mniej
        Global.AirTemperature = -20.f;
        // zmiana temperatury obraca wysięgniki na miejscu (Jan 2026-12-05: składanie od nowa zamrażało grę): części tam, gdzie przy
        // wczytaniu od razu w -20 °C, i nic nowego nie powstaje
        auto const alive = []( std::size_t const From ) {
            std::vector<std::pair<std::string, std::array<double, 6>>> list;
            for( std::size_t index = From; index < simulation::State.created.size(); ++index ) {
                auto const &made { simulation::State.created[ index ] };
                if( false == made.alive ) { continue; }
                auto const at { made.entry.find( " model 0 0 0 0 " ) };
                auto const file { at == std::string::npos ? made.entry : made.entry.substr( at + 15, made.entry.find( ' ', at + 15 ) - at - 15 ) };
                list.push_back( { file, { made.position.x, made.position.y, made.position.z, made.angles.x, made.angles.y, made.angles.z } } );
            }
            std::ranges::sort( list );
            return list;
        };
        auto const madebefore { simulation::State.created.size() };
        mock_span_types = true;
        catenary_scene_temperature();
        mock_span_types = false;
        auto const turned { alive( 0 ) };
        auto const madeturn { simulation::State.created.size() - madebefore };
        for( auto &made : simulation::State.created ) { made.alive = false; }
        catenary_scene_clear();
        auto const freshfrom { simulation::State.created.size() };
        {
            cParser fresh( "td_srodek_test.scm endcatenary" );
            mock_span_types = true;
            catenary_scene_load( fresh );
            catenary_scene_resolve();
            mock_span_types = false;
        }
        auto const assembled { alive( freshfrom ) };
        double worst { turned.size() == assembled.size() ? 0.0 : 1e9 }, worstangle { 0.0 };
        for( std::size_t k = 0; k < turned.size() && k < assembled.size(); ++k ) {
            // części kotwienia środkowego w połowie przęseł (5560 / 5570 / 6410) składa przęsło - w atrapie przęseł inaczej przy
            // wczytaniu i przy przebudowie, poza tym porównaniem
            if( turned[ k ].first.find( "/5570-" ) != std::string::npos || turned[ k ].first.find( "/5560-" ) != std::string::npos || turned[ k ].first.find( "/6410-" ) != std::string::npos ) { continue; }
            // najbliższa część z tym samym modelem
            auto best { 1e9 };
            auto bestangle { 0.0 };
            for( auto const &other : assembled ) {
                if( other.first != turned[ k ].first ) { continue; }
                auto const d { std::hypot( other.second[ 0 ] - turned[ k ].second[ 0 ], other.second[ 1 ] - turned[ k ].second[ 1 ], other.second[ 2 ] - turned[ k ].second[ 2 ] ) };
                if( d < best ) {
                    best = d;
                    bestangle = 0.0;
                    for( int a = 3; a < 6; ++a ) {
                        auto difference { std::fmod( std::abs( other.second[ a ] - turned[ k ].second[ a ] ), 360.0 ) };
                        bestangle = std::max( bestangle, std::min( difference, 360.0 - difference ) );
                    }
                }
            }
            worst = std::max( worst, best );
            worstangle = std::max( worstangle, bestangle );
        }
        std::printf( "  obrot na miejscu przy -20 C: czesci %zu / %zu, nowych %zu, najwieksza roznica %.4f m, %.3f st.\n", turned.size(), assembled.size(), madeturn, worst, worstangle );
        // nowe modele to tylko kotwienia, przęsła i kotwienie środkowe, żadnej rury wysięgnika (60xx)
        std::size_t tubes { 0 };
        for( auto k = madebefore; k < madebefore + madeturn; ++k ) {
            if( simulation::State.created[ k ].entry.find( "components/60" ) != std::string::npos ) { ++tubes; }
        }
        std::printf( "  nowe modele przy zmianie temperatury: %zu, w tym rur wysiegnikow %zu\n", madeturn, tubes );
        check( tubes == 0 && worst < 0.002 && worstangle < 0.05, "temperatura: wysiegniki obrocone na miejscu jak zlozone od nowa, bez skladania od nowa" );
        auto const *cold { catenary_anchor_result( 0 ) };
        if( cold != nullptr ) { std::printf( "  przy -20 °C: b %.3f, uwagi %d\n", cold->b, static_cast<int>( cold->warnings.size() ) ); for( auto const &w : cold->warnings ) { std::printf( "    %s\n", w.c_str() ); } }
        check( cold != nullptr && cold->b > 1.75 && cold->b < 1.75 + 84.0 * 17e-6 * 30.0 + 0.01, "kotwienie ciezarowe liczy odleglosc od kotwienia srodkowego (84 m, nie 700)" );
        // obrót wysięgników od temperatury: przy -20 °C lina 60 m od środkowego przesuwa się 60·17e-6·30 = 3,06 cm do niego,
        // m1 i m3 obracają się w przeciwne strony, m2 (środkowe) stoi; przy +10 °C wszystkie w swojej płaszczyźnie
        {
            auto const s1 { catenary_scene_swing( 0 ) }, s2 { catenary_scene_swing( 1 ) }, s3 { catenary_scene_swing( 2 ) };
            std::printf( "  obrot wysiegnikow przy -20 C: m1 %.3f, m2 %.3f, m3 %.3f st.\n", s1, s2, s3 );
            auto const spans { mock_span_bodies.size() };
            Global.AirTemperature = 40.f;
            catenary_scene_temperature();
            auto const w1 { catenary_scene_swing( 0 ) }, w3 { catenary_scene_swing( 2 ) };
            std::printf( "  przy +40 C: m1 %.3f, m3 %.3f st., przesla przebudowane %d\n", w1, w3, static_cast<int>( mock_span_bodies.size() - spans ) );
            Global.AirTemperature = 10.f;
            catenary_scene_temperature();
            auto const z1 { catenary_scene_swing( 0 ) }, z3 { catenary_scene_swing( 2 ) };
            check( s1 * s3 < 0.0 && std::abs( s2 ) < 1e-9 && std::abs( std::abs( s1 ) - std::abs( s3 ) ) < 0.05 && std::abs( s1 ) > 0.3 && std::abs( s1 ) < 1.5
                && w1 * s1 < 0.0 && w3 * s3 < 0.0 && std::abs( z1 ) < 1e-9 && std::abs( z3 ) < 1e-9 && mock_span_bodies.size() > spans,
                "obrot wysiegnikow od temperatury: od kotwienia srodkowego, przeciwnie po obu stronach, zero przy +10 C, przesla od nowa" );
        }
        // obrót od naciągu: brakujące ciężary w kotwieniu "km" (koniec łańcucha) - sieć po jego stronie krótsza, m3 obraca się w stronę
        // środkowego (tak jak przy mrozie), m1 (bez kotwienia po swojej stronie) stoi; po uzupełnieniu ciężarów znowu zero
        {
            auto const s3cold { catenary_scene_swing( 2 ) };   // +10 °C: zero
            auto data { *catenary_anchor_get( 0 ) };
            data.missing = 3;
            catenary_anchor_update( 0, data );
            auto const *weak { catenary_anchor_result( 0 ) };
            auto const shortening { weak != nullptr ? weak->shortening : -1.0 };
            auto const grounded { weak != nullptr && weak->grounded };
            auto const m1 { catenary_scene_swing( 0 ) }, m3 { catenary_scene_swing( 2 ) };
            std::printf( "  brakujace ciezary 3: skrocenie %.4f m, na gruncie %d, obrot m1 %.3f, m3 %.3f st.\n", weak != nullptr ? weak->shortening : -1.0, weak != nullptr && weak->grounded ? 1 : 0, m1, m3 );
            Global.AirTemperature = -20.f;
            catenary_scene_temperature();
            auto const frost { catenary_scene_swing( 2 ) };
            Global.AirTemperature = 10.f;
            catenary_scene_temperature();
            data.missing = 0;
            catenary_anchor_update( 0, data );
            auto const back { catenary_scene_swing( 2 ) };
            std::printf( "  mroz z brakami m3 %.3f, po uzupelnieniu %.3f\n", frost, back );
            check( std::abs( s3cold ) < 1e-9 && shortening > 0.0 && false == grounded && std::abs( m1 ) < 1e-9 && m3 * frost > 0.0 && std::abs( back ) < 1e-9,
                "obrot wysiegnikow od naciagu: brakujace ciezary skracaja siec po stronie kotwienia, wysiegnik w strone srodkowego, po uzupelnieniu zero" );
        }
        // w grze i w edytorze po kawałku (Jan 2026-12-05): kamera 10 km dalej - nic, przy sieci - przeliczone
        {
            Global.AirTemperature = -20.f;
            catenary_scene_temperature_later();
            mock_span_types = true;
            auto const far { catenary_scene_frame( glm::dvec3 { 0.0, 5.0, 10000.0 } ) };
            auto const before { catenary_scene_swing( 0 ) };
            catenary_scene_temperature_later();
            std::size_t near { 0 };
            for( int frame = 0; frame < 20; ++frame ) { near += catenary_scene_frame( glm::dvec3 { 0.0, 5.0, 150.0 } ); }
            mock_span_types = false;
            auto const after { catenary_scene_swing( 0 ) };
            std::printf( "  po kawalku: kamera daleko %zu, przy sieci %zu, obrot m1 %.3f -> %.3f st.\n", far, near, before, after );
            check( far == 0 && near > 0 && std::abs( before ) < 1e-9 && std::abs( after ) > 0.3, "temperatura po kawalku: daleko od kamery czeka, przy kamerze przeliczona" );
        }
        Global.AirTemperature = 10.f;
    }

    // 6a''. przęsło naprężenia: dwa łańcuchy z jednym wspólnym przęsłem (słupy na z = 60 i 120, przewody 0,3 m obok siebie):
    // wczytane - bieżnia wspólna łączona raz po wczytaniu; zasilacze różne - izolowane; w edytorze nowe przęsło dostaje "parallel"
    {
        auto a { entry }, b { entry }, c { entry }, d { entry }, e { entry }, f { entry };
        a.name = "o1"; b.name = "o2"; c.name = "o3"; d.name = "o4"; e.name = "o5"; f.name = "o6";
        auto const place = [ & ]( catenary::suspension &S, double const Z, double const Shift ) {
            S.at[ 2 ] = S.rope[ 2 ] = S.pole[ 2 ] = Z;
            S.at[ 0 ] += Shift; S.rope[ 0 ] += Shift;
        };
        place( a, 0.0, 0.0 ); place( b, 60.0, 0.0 ); place( c, 120.0, 0.0 );
        place( d, 60.0, 0.3 ); place( e, 120.0, 0.3 ); place( f, 180.0, 0.3 );
        catenary::chain one, two;
        one.name = "na"; one.power = "pwr01"; one.type = "C120-2C"; one.suspensions = { "o1", "o2", "o3" };
        two.name = "nb"; two.power = "pwr02"; two.type = "C120-2C"; two.suspensions = { "o4", "o5", "o6" };
        std::string text;
        for( auto const *item : { &a, &b, &c, &d, &e, &f } ) { text += catenary::write_suspension( *item ) + "\n"; }
        text += catenary::write_chain( one ) + "\n" + catenary::write_chain( two ) + "\n";
        { std::ofstream out { "tests/catenary/td_naprezenie_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        cParser directive( "td_naprezenie_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        auto const overlaps { catenary_chain_overlaps( 0 ) };
        // po wczytaniu (przed InitTraction) łączy catenary_scene_loaded() - wpis w logu; gdy sceneria już była zainicjowana, przęsło
        // drugiego łańcucha ma "parallel" od razu w treści
        auto const inbody { std::any_of( mock_span_bodies.begin(), mock_span_bodies.end(), []( std::string const &B ) { return B.find( " parallel na_2" ) != std::string::npos; } ) };
        auto const linked { inbody || std::any_of( logs.begin(), logs.end(), []( std::string const &L ) { return L.find( "tension overlaps" ) != std::string::npos; } ) };
        std::printf( "  naprezenie: nakladek %zu, log %d, bledy %zu\n", overlaps.size(), linked ? 1 : 0, errors.size() );
        for( auto const &o : overlaps ) { std::printf( "    z %zu: przesel %zu (pierwsze %zu), krzyzowe %zu, zwarte %d\n", o.other, o.spans.size(), o.spans.empty() ? 99 : o.spans.front(), o.crossing.size(), o.connected ? 1 : 0 ); }
        for( auto const &e : errors ) { std::printf( "    blad: %s\n", e.c_str() ); }
        // od 2ca55067 (2026-12-13) nakładka bez izolowanych końców jest zwarta, jakkolwiek nazywają się zasilacze
        auto good { overlaps.size() == 1 && overlaps.front().other == 1 && overlaps.front().spans == std::vector<std::size_t>{ 1 } && overlaps.front().other_spans == std::vector<std::size_t>{ 0 }
            && overlaps.front().crossing.empty() && overlaps.front().connected && linked && errors.empty() };
        // edytor: łańcuch nb od nowa - jego wspólne przęsło dostaje "parallel na_2"
        mock_span_bodies.clear(); mock_span_names.clear();
        auto changed { *catenary_chain_get( 1 ) };
        changed.power = "pwr01";
        auto const createdfrom { simulation::State.created.size() };
        // przęsła liczone wg typu (C120-2C: lina i dwa przewody): przy każdym słupie krzyżowym jedna linka lina - lina z "S" do obu przewodów
        // łańcucha przelotowego (karta 33-0640), czyli 2 x 6601 i 2 x 6605 na łącznik
        mock_span_types = true;
        catenary_chain_update( 0, *catenary_chain_get( 0 ) );
        auto const createdfrom2 { simulation::State.created.size() };
        catenary_chain_update( 1, changed );
        mock_span_types = false;
        // zaciski łączników 0640 z modeli (Jan 2026-12-04): 6605 na linach, 6601 na przewodach
        std::size_t wireclamps { 0 }, ropeclamps { 0 };
        (void)createdfrom;
        for( auto item { createdfrom2 }; item < simulation::State.created.size(); ++item ) {
            auto const &name { simulation::State.created[ item ].entry };
            if( name.find( "6601-01.t3d" ) != std::string::npos ) { ++wireclamps; }
            if( name.find( "6605-01.t3d" ) != std::string::npos ) { ++ropeclamps; }
            if( std::getenv( "DBG0640" ) != nullptr && ( name.find( "6605-01" ) != std::string::npos || name.find( "6601-01" ) != std::string::npos ) ) {
                auto const &p { simulation::State.created[ item ].position };
                std::printf( "    %s %.3f %.3f %.3f\n", name.substr( name.find( "66" ), 7 ).c_str(), p.x, p.y, p.z );
            }
        }
        std::printf( "  laczniki 0640: zaciski 6601 %zu, 6605 %zu\n", wireclamps, ropeclamps );
        auto const index { std::find( mock_span_names.begin(), mock_span_names.end(), std::string( "nb_1" ) ) };
        good = good && index != mock_span_names.end() && mock_span_bodies[ static_cast<std::size_t>( index - mock_span_names.begin() ) ].find( " parallel na_2" ) != std::string::npos
            && catenary_chain_overlaps( 1 ).size() == 1 && catenary_chain_overlaps( 1 ).front().connected;
        // jedno wspólne przęsło (czterosłupowe): łączniki przy obu słupach krzyżowych, rysuje łańcuch o wyższym numerze
        auto const connectors { catenary_chain_connectors( 1 ) }, connectorsother { catenary_chain_connectors( 0 ) };
        std::printf( "  laczniki 0640 przy jednym wspolnym przesle: %zu trojkatow (drugi lancuch %zu)\n", connectors, connectorsother );
        good = good && connectors > 0 && connectorsother == 0 && wireclamps == 2 * 2 && ropeclamps == 2 * 2;
        // sieć 10 (C95-C): jeden łącznik w połowie przęsła zamiast dwóch przy słupach krzyżowych (użytkownik 2026-11-22)
        {
            auto single { *catenary_chain_get( 1 ) };
            auto const kept { single.type };
            single.type = "C95-C";
            catenary_chain_update( 1, single );
            auto const one { catenary_chain_connectors( 1 ) };
            std::printf( "  laczniki 0640 w sieci 10: %zu trojkatow\n", one );
            good = good && one > 0 && one < connectors;
            single.type = kept;
            catenary_chain_update( 1, single );
        }
        {
            auto isolated { *catenary_chain_get( 1 ) };
            isolated.isolated[ 0 ] = true;
            auto const from { simulation::State.created.size() };
            catenary_chain_update( 1, isolated );
            good = good && catenary_chain_connectors( 1 ) == 0 && false == catenary_chain_overlaps( 1 ).front().connected;
            int insulators { 0 }, clamps { 0 };
            for( auto i { from }; i < simulation::State.created.size(); ++i ) {
                if( simulation::State.created[ i ].entry.find( "components/7150-01.t3d" ) != std::string::npos ) { ++insulators; }
                if( simulation::State.created[ i ].entry.find( "components/5120-01.t3d" ) != std::string::npos ) { ++clamps; }
            }
            std::printf( "  izolowane przeslo naprezenia (kotwienie startu: %s): 7150 %d, 5120 %d\n", isolated.anchor_start.c_str(), insulators, clamps );
            good = good && ( isolated.anchor_start.empty() || ( insulators >= 2 && clamps == 2 * insulators ) );
            isolated.isolated[ 0 ] = false;
            catenary_chain_update( 1, isolated );
        }
        // dwa wspólne przęsła (słup krzyżowy na z = 120): łańcuch nb przedłużony wstecz, zwarte - łącznik 0640 bez błędów
        auto g { entry }; g.name = "o7"; place( g, 0.0, 0.3 );
        catenary_scene_add( "td_naprezenie_test.scm", g );
        auto longer { *catenary_chain_get( 1 ) };
        longer.suspensions = { "o7", "o4", "o5", "o6" };
        catenary_chain_update( 1, longer );
        auto const twospans { catenary_chain_overlaps( 1 ) };
        if( false == twospans.empty() ) { std::printf( "  dwa wspolne: przesel %zu, krzyzowe %zu, zwarte %d\n", twospans.front().spans.size(), twospans.front().crossing.size(), twospans.front().connected ? 1 : 0 ); }
        good = good && twospans.size() == 1 && twospans.front().spans.size() == 2 && twospans.front().crossing.size() == 1 && twospans.front().connected && errors.empty();
        // połączenie 0648 łańcucha na z łańcuchem nb (2026-11-22): w przęśle na, nad którym idzie nb
        {
            auto joined { *catenary_chain_get( 0 ) };
            for( auto const &name : joined.suspensions ) {
                catenary::chain::connection connection;
                connection.after = name; connection.card = "0648"; connection.other = catenary_chain_get( 1 )->name; connection.at = 3.0;
                joined.connections.push_back( connection );
            }
            catenary_chain_update( 0, joined );
            auto const triangles { catenary_chain_connections( 0 ) };
            std::printf( "  polaczenie 0648 z drugim lancuchem: %zu trojkatow\n", triangles );
            good = good && triangles > 0;
            // samo przesunięcie połączenia ("at"): tylko części przęsła od nowa, łączniki dalej są
            for( auto &connection : joined.connections ) { connection.at = 5.0; }
            auto const started { std::chrono::steady_clock::now() };
            catenary_chain_update( 0, joined );
            auto const moved { std::chrono::duration<double, std::milli>( std::chrono::steady_clock::now() - started ).count() };
            auto const after { catenary_chain_connections( 0 ) };
            std::printf( "  polaczenie przesuniete na 5 m: %zu trojkatow, %.1f ms, zapis \"at 5\": %d\n", after, moved,
                         catenary::write_chain( *catenary_chain_get( 0 ) ).find( " 5" ) != std::string::npos ? 1 : 0 );
            good = good && after > 0 && catenary_chain_get( 0 )->connections.front().at == 5.0;
            joined.connections.clear();
            catenary_chain_update( 0, joined );
        }
        // łańcuch rozebrany (2026-11-23): bez przęseł, zapis i odczyt; z powrotem - przęsła wracają
        {
            auto stripped { *catenary_chain_get( 1 ) };
            stripped.dismantled = 2;
            mock_span_names.clear(); mock_span_bodies.clear();
            catenary_chain_update( 1, stripped );
            auto const written { catenary::write_chain( stripped ) };
            // przęsła tylko jako nosiciele lin uszynienia: bez zasilacza, przewody i lina w przerwie na całej długości
            auto none { true };
            for( std::size_t k = 0; k < mock_span_names.size(); ++k ) {
                if( mock_span_names[ k ].rfind( stripped.name + "_", 0 ) != 0 ) { continue; }
                auto const &body { mock_span_bodies[ k ] };
                if( body.rfind( "none 0 0", 0 ) != 0 || body.find( "gap contact -1" ) == std::string::npos || body.find( "gap messenger -1" ) == std::string::npos ) { none = false; }
            }
            stripped.dismantled = 0;
            mock_span_names.clear();
            catenary_chain_update( 1, stripped );
            auto const back { std::any_of( mock_span_names.begin(), mock_span_names.end(), [ & ]( std::string const &N ) { return N.rfind( stripped.name + "_", 0 ) == 0; } ) };
            std::printf( "  lancuch rozkradziony: bez przesel %d, po przywroceniu przesla %d; %s\n", none ? 1 : 0, back ? 1 : 0, written.substr( 0, 90 ).c_str() );
            good = good && none && back && written.find( " dismantled looted" ) != std::string::npos;
        }
        std::remove( "tests/catenary/td_naprezenie_test.scm" );
        check( good, "przeslo naprezenia: wspolne przeslo wykryte, biezna wspolna po wczytaniu i w edytorze, izolowane / zwarte wg zasilacza, slup krzyzowy" );
    }

    // 6a4. uszynienie grupowe: uchwyty 6120-01 na górze słupów 1611-11 (wykonanie z danych słupa), zapis i odczyt
    {
        auto a { entry }, b { entry }, c { entry };
        a.name = "e1"; b.name = "e2"; c.name = "e3";
        b.at[ 2 ] = b.rope[ 2 ] = b.pole[ 2 ] = 60.0; c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 120.0;
        catenary::chain line;
        line.name = "ne"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "e1", "e2", "e3" };
        catenary::earthing earth;
        earth.name = "u1"; earth.poles = { "e1", "e2", "e3" };
        auto const written { catenary::write_earthing( earth ) };
        std::string text;
        for( auto const *item : { &a, &b, &c } ) { text += catenary::write_suspension( *item ) + "\n"; }
        text += catenary::write_chain( line ) + "\n" + written + "\n";
        std::vector<std::string> tokens; std::istringstream words { text };
        for( std::string word; words >> word; ) { tokens.push_back( word ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "uszynienie", parsed, problems );
        auto good { problems.empty() && parsed.earthings.size() == 1 && catenary::write_earthing( parsed.earthings.front() ) == written };
        { std::ofstream out { "tests/catenary/td_uszynienie_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear();
        auto const before { simulation::State.created.size() };
        cParser directive( "td_uszynienie_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        auto holders { 0 };
        for( auto i { before }; i < simulation::State.created.size(); ++i ) { if( simulation::State.created[ i ].entry.find( "components/6120-01.t3d" ) != std::string::npos ) { ++holders; } }
        std::printf( "  uszynienie: uchwytow %d, czesci %zu\n", holders, catenary_earthing_parts( 0 ) );
        for( auto const &l : logs ) { if( l.find( "earthing" ) != std::string::npos ) { std::printf( "    %s\n", l.c_str() ); } }
        good = good && holders == 3 && catenary_earthing_parts( 0 ) == 3 && errors.empty();
        // słup bez uchwytu (użytkownik 2026-11-30): środkowy e2 - bez części, zapis "bare"; na końcu sekcji ustawienie bez znaczenia
        {
            auto bare { *catenary_earthing_get( 0 ) };
            catenary::earthing_holder middle; middle.pole = "e2"; middle.bare = true;
            bare.set_holder( middle );
            auto const parts { catenary_earthing_update( 0, bare ) ? catenary_earthing_parts( 0 ) : 0u };
            auto const text { catenary::write_earthing( bare ) };
            catenary::earthing_holder end; end.pole = "e1"; end.bare = true;
            bare.set_holder( end );
            auto const ends { catenary_earthing_update( 0, bare ) ? catenary_earthing_parts( 0 ) : 0u };
            std::printf( "  uszynienie, e2 bez uchwytu: czesci %zu (z e1 'bare' na koncu %zu); %s\n", parts, ends, text.c_str() );
            good = good && parts == 2 && ends == 2 && text.find( "holder e2 bare" ) != std::string::npos;
            middle.bare = false; end.bare = false;
            bare.set_holder( middle ); bare.set_holder( end );
            good = good && catenary_earthing_update( 0, bare ) && catenary_earthing_parts( 0 ) == 3;
        }
        // podstacja nowej sieci (2026-11-30): dodanie, zmiana, zapis do pliku sieci, usunięcie
        {
            catenary::substation station;
            station.name = catenary_scene_new_substation_name( "td_uszynienie_test.scm", false );
            station.at[ 0 ] = 1.0;
            catenary::substation_outlet outlet; outlet.name = "10"; station.outlets.push_back( outlet );
            auto const index { catenary_substation_add( "td_uszynienie_test.scm", station ) };
            station.voltage = 3400.0;
            auto const updated { catenary_substation_update( index, station ) && catenary_substation_get( index )->voltage == 3400.0 };
            auto const lines { catenary_scene_entries( "td_uszynienie_test.scm" ) };
            auto const saved { std::any_of( lines.begin(), lines.end(), [ & ]( std::string const &L ) { return L.find( station.name + " substation at 1.000 0.000 0.000 voltage 3400" ) != std::string::npos; } ) };
            // zmiana nazwy: łańcuch z nią jako zasilaczem i współpracujący wyłącznik drugiej podstacji idą za nią; nazwa zajęta - nie
            auto renamed { true };
            {
                catenary::substation other;
                other.name = "td_ks_test";
                catenary::substation_outlet paired; paired.name = "10"; paired.partner = station.name + ".10"; other.outlets.push_back( paired );
                auto const second { catenary_substation_add( "td_uszynienie_test.scm", other ) };
                std::size_t fed { catenary_chain_size() };
                for( std::size_t k = 0; k < catenary_chain_size(); ++k ) { if( catenary_chain_get( k ) != nullptr ) { fed = k; break; } }
                std::string powered;
                if( fed < catenary_chain_size() ) {
                    auto chain { *catenary_chain_get( fed ) };
                    powered = chain.power;
                    chain.power = station.name;
                    catenary_chain_update( fed, chain );
                }
                renamed = catenary_substation_rename( index, "td_pt_nowa" ) && catenary_substation_get( index )->name == "td_pt_nowa"
                    && catenary_substation_get( second )->outlets[ 0 ].partner == "td_pt_nowa.10"
                    && ( fed >= catenary_chain_size() || catenary_chain_get( fed )->power == "td_pt_nowa" )
                    && false == catenary_substation_rename( index, "td_ks_test" ) && false == catenary_substation_rename( index, "z spacja" );
                if( fed < catenary_chain_size() ) {
                    auto chain { *catenary_chain_get( fed ) };
                    chain.power = powered;
                    catenary_chain_update( fed, chain );
                }
                catenary_substation_remove( second );
                std::printf( "  zmiana nazwy podstacji (lancuch %s): %d\n", fed < catenary_chain_size() ? "jest" : "brak", renamed ? 1 : 0 );
            }
            catenary_substation_remove( index );
            good = good && renamed;
            std::printf( "  podstacja %s: zmiana %d, w pliku %d, po usunieciu %d\n", station.name.c_str(), updated ? 1 : 0, saved ? 1 : 0, catenary_substation_get( index ) == nullptr ? 1 : 0 );
            good = good && updated && saved && catenary_substation_get( index ) == nullptr && station.name == "td_uszynienie_test_pt1";
        }
        // edycja: uszynienie przez dwa słupy - uchwyty od nowa
        auto shorter { *catenary_earthing_get( 0 ) };
        shorter.poles = { "e1", "e2" };
        good = good && catenary_earthing_update( 0, shorter ) && catenary_earthing_parts( 0 ) == 2;
        std::remove( "tests/catenary/td_uszynienie_test.scm" );
        check( good, "uszynienie grupowe: zapis i odczyt, uchwyty 6120-01 na slupach 1611-11, edycja" );

        // 6a4b. ustawienia na słupie: wysięgnik 6130 (karta 0806) na e2, od toru na e3, regulacja wysokości; zapis i odczyt
        auto custom { *catenary_earthing_get( 0 ) };
        custom.poles = { "e1", "e2", "e3" };
        catenary::earthing_holder arm; arm.pole = "e2"; arm.arm = true; arm.raise = -0.5;
        catenary::earthing_holder away; away.pole = "e3"; away.away = true;
        custom.set_holder( arm ); custom.set_holder( away );
        auto const line6130 { catenary::write_earthing( custom ) };
        std::vector<std::string> words6130; std::istringstream stream6130 { line6130 };
        for( std::string word; stream6130 >> word; ) { words6130.push_back( word ); }
        catenary::suspension_file reread; std::vector<std::string> problems6130;
        catenary::parse_suspensions( words6130, "uszynienie", reread, problems6130 );
        auto good6130 { problems6130.empty() && reread.earthings.size() == 1 && catenary::write_earthing( reread.earthings.front() ) == line6130 };
        auto const from { simulation::State.created.size() };
        good6130 = good6130 && catenary_earthing_update( 0, custom );
        std::map<std::string, std::string> made;
        for( auto i { from }; i < simulation::State.created.size(); ++i ) {
            auto const &entry6130 { simulation::State.created[ i ].entry };
            for( auto const *name : { "6120-01", "6130-01", "6130-02", "6130-03", "6130-00", "6130" } ) {
                if( entry6130.find( std::string( "components/" ) + name + ".t3d" ) != std::string::npos ) { made[ name ] = entry6130.substr( entry6130.find( " angles " ) ); }
            }
        }
        // 1611-11: głębokość u góry 0,200, 0,0122 m/m; wysięgnik 0,5 m niżej niż domyślnie - nadal najkrótsze śruby (6130-01, do 0,223)
        std::printf( "  uszynienie z 6130: %s | czesci %zu | e2: %s | e3: %s\n", line6130.c_str(), catenary_earthing_parts( 0 ),
            catenary_earthing_holder_text( 0, "e2" ).c_str(), catenary_earthing_holder_text( 0, "e3" ).c_str() );
        for( auto const &item : made ) { std::printf( "    %s%s\n", item.first.c_str(), item.second.c_str() ); }
        // wysięgnik w modelu mocowania (bez osobnego "6130"), tył 6130-00 bez obrotu (Jan 2026-11-16)
        good6130 = good6130 && made.count( "6130-01" ) && 0 == made.count( "6130" ) && made.count( "6130-00" ) && made.count( "6120-01" )
            && catenary_earthing_parts( 0 ) == 4 && made[ "6130-00" ] == made[ "6130-01" ];
        // tekstury: wszystkie części wysięgnika na teksturze uszynienia; dawna sama "siec" (bez obrazka, Jan 2026-11-28) czytana jako
        // siec_new, więc uszynienia_new, a uchwyt 6120 - siec_new
        for( auto i { from }; i < simulation::State.created.size(); ++i ) {
            auto const &entry6130 { simulation::State.created[ i ].entry };
            if( entry6130.find( "components/6130-0" ) != std::string::npos ) { good6130 = good6130 && entry6130.find( ".t3d siec_trakcyjna/uszynienia_new " ) != std::string::npos; }
            if( entry6130.find( "components/6120-01.t3d " ) != std::string::npos ) { good6130 = good6130 && entry6130.find( ".t3d siec_trakcyjna/siec_new " ) != std::string::npos; }
        }
        // własna tekstura uchwytu na słupie (Jan 2026-11-28): "holder_skin" w zapisie, części na tym słupie z niej
        {
            auto const before { simulation::State.created.size() };
            arm.skin = "siec_trakcyjna/siec_old"; custom.set_holder( arm );
            auto skinned { catenary_earthing_update( 0, custom ) && catenary::write_earthing( custom ).find( "holder_skin siec_trakcyjna/siec_old" ) != std::string::npos };
            std::size_t old6130 { 0 };
            for( auto i { before }; i < simulation::State.created.size(); ++i ) {
                if( simulation::State.created[ i ].entry.find( "components/6130-0" ) != std::string::npos && simulation::State.created[ i ].entry.find( " siec_trakcyjna/uszynienia_old " ) != std::string::npos ) { ++old6130; }
            }
            skinned = skinned && old6130 > 0;
            std::printf( "    e2 z wlasna tekstura: czesci 6130 na uszynienia_old %zu  %s\n", old6130, skinned ? "OK" : "BLAD" );
            good6130 = good6130 && skinned;
            arm.skin.clear(); custom.set_holder( arm );
            catenary_earthing_update( 0, custom );
        }
        // za głęboko (śruby za krótkie): 3 m w dół - 0,237 m, wystarcza 6130-02
        arm.raise = -3.0; custom.set_holder( arm );
        good6130 = good6130 && catenary_earthing_update( 0, custom ) && catenary_earthing_holder_text( 0, "e2" ).find( "6130-02" ) == 0;
        std::printf( "    e2 trzy metry nizej: %s\n", catenary_earthing_holder_text( 0, "e2" ).c_str() );
        // dłuższy wysięgnik (6131, Jan 2026-11-16): "long" w zapisie i mocowanie 6131
        arm.raise = -0.5; arm.longer = true; custom.set_holder( arm );
        good6130 = good6130 && catenary_earthing_update( 0, custom ) && catenary_earthing_holder_text( 0, "e2" ).find( "6131-01" ) == 0
            && catenary::write_earthing( custom ).find( "holder e2 arm long raise -0.5" ) != std::string::npos;
        std::printf( "    e2 dlugi: %s\n", catenary_earthing_holder_text( 0, "e2" ).c_str() );
        check( good6130, "uszynienie: wysiegnik 6130 z mocowaniem wg glebokosci slupa, tyl 6130-00 bez obrotu, tekstura uszynienia, uchwyt od toru, wysokosc; zapis i odczyt" );
    }

    // rozstawione odciągi 0314 z wysięgnikiem samej liny 1013 w osi słupa, wszystkie trzy na liście łańcucha (Jan 2026-12-22, lk61): lina
    // prosto przez 1013, drut prosto między odciągami, a przęsła po 0,59 m liczą się wg typu sieci
    {
        catenary_scene_clear(); errors.clear();
        { std::ofstream out { "tests/catenary/td_rozstaw_test.scm", std::ios::binary };
          out <<
               "node 1000 0 s0116 suspension scheme 1124 1 at -23961.344 258.484 2126.418 rope -23961.344 260.184 2126.418 pole 1611-11 -23958.432 252.884 2125.943 endsuspension\n"
               "node 1000 0 s0117 suspension scheme 314 1 at -23955.867 258.466 2159.764 rope -23955.867 260.130 2159.764 pole 1611-11 -23953.338 252.866 2158.750 umbrella rozstaw_s0117 spread -23953.242 252.866 2159.336 endsuspension\n"
               "node 1000 0 s0118 suspension scheme 793 1 at -23952.760 258.606 2177.211 rope -23952.760 259.606 2177.211 pole 1611-11 -23950.144 252.856 2176.785 endsuspension\n"
               "node 1000 0 s0119 suspension scheme 314 1 at -23956.098 258.466 2158.598 rope -23956.098 260.146 2158.598 pole 1611-11 -23953.338 252.866 2158.750 umbrella rozstaw_s0117 spread -23953.433 252.866 2158.163 endsuspension\n"
               "node 1000 0 s0120 suspension scheme 1013 1 at -23955.963 258.466 2159.178 rope -23955.963 260.166 2159.178 pole 1611-11 -23953.338 252.866 2158.750 shared_pole endsuspension\n"
               "node -1 0 r chain power none voltage 3000 current 4500 resistivity 0.01 material cu thickness 3 state 4 type YwsC120-2C hangers 0.4 4 3 0.04 suspensions s0118 s0117 s0120 s0119 s0116 endchain\n"; }
        mock_span_bodies.clear(); mock_span_names.clear();
        cParser directive( "td_rozstaw_test.scm endcatenary" );
        mock_span_types = true;
        catenary_scene_load( directive );
        catenary_scene_resolve();
        mock_span_types = false;
        std::map<std::string, std::array<glm::dvec3, 4>> spans;
        for( std::size_t k = 0; k < mock_span_bodies.size(); ++k ) {
            std::istringstream words { mock_span_bodies[ k ].substr( mock_span_bodies[ k ].find( '\n' ) ) };
            for( auto &point : spans[ mock_span_names[ k ] ] ) { words >> point.x >> point.y >> point.z; }
        }
        auto const &a { spans[ "r_2" ] };
        auto const &b { spans[ "r_3" ] };
        glm::dvec3 const holder { -23955.963, 260.166, 2159.178 };
        // odległość punktu od prostej przez dwa inne
        auto const off = []( glm::dvec3 const &P, glm::dvec3 const &A, glm::dvec3 const &B ) { return glm::length( glm::cross( P - A, glm::normalize( B - A ) ) ); };
        auto const rope { glm::length( a[ 3 ] - holder ) < 0.002 && glm::length( b[ 2 ] - holder ) < 0.002 && off( a[ 2 ], holder, spans[ "r_1" ][ 2 ] ) < 0.005 };
        auto const wire { off( a[ 1 ], a[ 0 ], b[ 1 ] ) < 0.002 };
        auto good { errors.empty() && spans.size() == 4 && rope && wire };
        for( std::size_t k = 1; k < 3; ++k ) {
            auto const *span { catenary_chain_member_span( 0, k ) };
            good = good && span != nullptr && false == catenary_span_symbol( *span ).empty();
        }
        std::printf( "  rozstawione: lina %d, drut %d, przesel %zu, bledow %zu\n", rope, wire, spans.size(), errors.size() );
        check( good, "rozstawione odciagi z wysiegnikiem samej liny na liscie: lina przez 1013, drut miedzy odciagami, krotkie przesla wg typu" );
        // ruszony jeden odciąg: drut nad 1013 idzie dalej prosto między odciągami, z obu stron ten sam punkt (Jan 2026-12-22: łamał się w
        // osi, bo przęsło po drugiej stronie 1013 zostawało na starym miejscu)
        for( auto const *moved : { "s0117", "s0119", "s0116", "s0118" } ) {
            for( std::size_t k = 0; k < catenary_scene_size(); ++k ) {
                auto const *data { catenary_scene_get( k ) };
                if( data == nullptr || data->name != moved ) { continue; }
                auto changed { *data };
                changed.at[ 0 ] += 0.12; changed.at[ 2 ] += 0.09;
                changed.rope[ 0 ] += 0.12; changed.rope[ 2 ] += 0.09;
                catenary_scene_update( k, changed );
                break;
            }
            std::array<std::array<glm::dvec3, 4>, 4> now;
            auto known { true };
            for( std::size_t k = 0; k < 4; ++k ) {
                auto const *span { catenary_chain_member_span( 0, k ) };
                known = known && span != nullptr;
                if( false == known ) { break; }
                now[ k ] = { span->pPoint1, span->pPoint2, span->pPoint3, span->pPoint4 };
            }
            auto joined { known };
            for( std::size_t k = 0; k + 1 < 4; ++k ) { joined = joined && glm::length( now[ k ][ 1 ] - now[ k + 1 ][ 0 ] ) < 0.002 && glm::length( now[ k ][ 3 ] - now[ k + 1 ][ 2 ] ) < 0.002; }
            auto const straight { off( now[ 1 ][ 1 ], now[ 1 ][ 0 ], now[ 2 ][ 1 ] ) < 0.002 };
            auto const ropes { off( now[ 0 ][ 3 ], now[ 0 ][ 2 ], now[ 1 ][ 3 ] ) < 0.005 && off( now[ 2 ][ 3 ], now[ 2 ][ 2 ], now[ 3 ][ 3 ] ) < 0.005 };
            std::printf( "  ruszony %s: znane %d, polaczone %d, drut prosto %d, lina prosto %d\n", moved, known, joined, straight, ropes );
            check( joined && straight && ropes, "rozstawione po ruszeniu wysiegnika: drut prosto miedzy odciagami, lina prosto od 1013, przesla sie schodza" );
        }
        catenary_scene_clear();
        std::remove( "tests/catenary/td_rozstaw_test.scm" );
    }

    // kotwienie na słupie z innego pliku (recenzja PR 1050): w obu kolejnościach plików przęsła powstają raz, przed InitTraction, a drugie
    // wiązanie (catenary_scene_resolve po catenary_scene_loaded) już ich nie rusza - inaczej łańcuch zostawał bez sąsiadów i zasilania
    {
        auto const write = []( char const *Name, std::string const &Text ) { std::ofstream out { std::string( "tests/catenary/" ) + Name, std::ios::binary }; out << Text; };
        write( "td_obcy_a_test.scm",
            "node 1000 0 p1 suspension scheme 1112 1 at 0 5.6 0 rope 0 7.3 0 pole 1611-11 3.0 0 0 endsuspension\n"
            "node 1000 0 p2 suspension scheme 1112 1 at 0 5.6 50 rope 0 7.3 50 pole 1611-11 3.0 0 50 endsuspension\n"
            "node 1000 0 k1 anchor device 0461 network YwsC120-2C pole 1611-11 3.0 0 100 on q1 file td_obcy_b_test.scm toward 0 0 50 distance 600 endanchor\n"
            "node -1 0 obcy chain power none voltage 3000 current 4500 resistivity 0.01 material cu thickness 3 state 0 type YwsC120-2C hangers 0.4 4 3 0.04 anchor_end k1 suspensions p1 p2 endchain\n" );
        write( "td_obcy_b_test.scm", "node 1000 0 q1 suspension scheme 1112 1 at 0 5.6 100 rope 0 7.3 100 pole 1611-11 3.0 0 100 endsuspension\n" );
        std::array<std::string, 2> last;
        for( auto const order : { 0, 1 } ) {
            catenary_scene_clear(); errors.clear();
            mock_span_bodies.clear(); mock_span_names.clear();
            auto const deleted { mock_deleted_spans };
            for( auto const *name : { order == 0 ? "td_obcy_a_test.scm endcatenary" : "td_obcy_b_test.scm endcatenary", order == 0 ? "td_obcy_b_test.scm endcatenary" : "td_obcy_a_test.scm endcatenary" } ) {
                cParser directive( name );
                catenary_scene_load( directive );
            }
            catenary_scene_loaded();
            std::array<TTraction const *, 2> const before { catenary_chain_member_span( 0, 0 ), catenary_chain_member_span( 0, 1 ) };
            auto const made { mock_span_bodies.size() };
            if( made > 0 ) { last[ static_cast<std::size_t>( order ) ] = mock_span_bodies.back(); }
            catenary_scene_resolve();
            auto const kept { before[ 0 ] != nullptr && before[ 1 ] != nullptr && before[ 0 ] == catenary_chain_member_span( 0, 0 ) && before[ 1 ] == catenary_chain_member_span( 0, 1 ) };
            std::printf( "  obce kotwienie, kolejnosc %d: przesel %zu, usunietych %d, te same %d, bledow %zu %s\n", order, made, mock_deleted_spans - deleted, kept, errors.size(), errors.empty() ? "" : errors.front().c_str() );
            check( made == 2 && mock_deleted_spans == deleted && kept && errors.empty(), "kotwienie na slupie innego pliku: przesla raz, przed laczeniem, i drugie wiazanie ich nie rusza" );
        }
        check( last[ 0 ] == last[ 1 ] && false == last[ 0 ].empty(), "kotwienie na slupie innego pliku: to samo w obu kolejnosciach plikow" );
        // pliku słupa nie ma w scenerii: jeden błąd, łańcuch bez kotwienia
        catenary_scene_clear(); errors.clear();
        { cParser directive( "td_obcy_a_test.scm endcatenary" ); catenary_scene_load( directive ); }
        catenary_scene_loaded();
        catenary_scene_resolve();
        check( std::ranges::count_if( errors, []( std::string const &Error ) { return Error.find( "doesn't include" ) != std::string::npos; } ) == 1, "kotwienie na slupie pliku, ktorego nie ma: jeden blad" );

        catenary_scene_clear(); errors.clear();
        std::remove( "tests/catenary/td_obcy_a_test.scm" );
        std::remove( "tests/catenary/td_obcy_b_test.scm" );
    }

    // 6a6. sekcje uszynienia (Jan 2026-11-09): "from ... to" po łańcuchu, końce z kotwieniem 0492 i punkt izolujący 0493 między
    // sekcjami, lina z naciągu; słup wstawiony do łańcucha sam wchodzi do sekcji
    {
        std::vector<catenary::suspension> poles;
        for( int k = 0; k < 6; ++k ) {
            auto item { entry };
            item.name = "g" + std::to_string( k + 1 );
            item.at[ 2 ] = item.rope[ 2 ] = item.pole[ 2 ] = 60.0 * k;
            poles.push_back( item );
        }
        catenary::chain line;
        line.name = "ng"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "g1", "g2", "g3", "g4", "g5", "g6" };
        catenary::earthing first, second;
        first.name = "us1"; first.from = "g1"; first.to = "g3"; first.start = "plain"; first.end = "split";
        catenary::earthing_holder off; off.pole = "g2"; off.nojumper = true; off.shift = 0.25;
        first.set_holder( off );
        second.name = "us2"; second.from = "g4"; second.to = "g6"; second.start = "split"; second.end = "anchor";
        std::string text;
        for( auto const &item : poles ) { text += catenary::write_suspension( item ) + "\n"; }
        text += catenary::write_earthing( first ) + "\n" + catenary::write_earthing( second ) + "\n" + catenary::write_chain( line ) + "\n";
        std::vector<std::string> words; std::istringstream stream { text };
        for( std::string word; stream >> word; ) { words.push_back( word ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( words, "sekcje", parsed, problems );
        auto good { problems.empty() && parsed.earthings.size() == 2 && catenary::write_earthing( parsed.earthings[ 0 ] ) == catenary::write_earthing( first ) };
        { std::ofstream out { "tests/catenary/td_sekcje_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        cParser directive( "td_sekcje_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        // części policzone po jednym składaniu obu sekcji (zmiana us2 składa też us1, która kończy się punktem izolującym)
        auto const before { simulation::State.created.size() };
        catenary_earthing_update( 1, *catenary_earthing_get( 1 ) );
        std::map<std::string, int> made;
        for( auto i { before }; i < simulation::State.created.size(); ++i ) {
            auto const &e { simulation::State.created[ i ].entry };
            auto const at { e.find( "components/" ) };
            if( at == std::string::npos ) { continue; }
            ++made[ e.substr( at + 11, e.find( ".t3d" ) - at - 11 ) ];
        }
        std::string list;
        for( auto const &item : made ) { list += " " + item.first + "x" + std::to_string( item.second ); }
        auto const p1 { catenary_earthing_poles( 0 ) }, p2 { catenary_earthing_poles( 1 ) };
        std::printf( "  sekcje: us1 %zu slupow %.0f m (czesci %zu), us2 %zu slupow (czesci %zu); wstawione:%s\n", p1.size(), catenary_earthing_length( 0 ),
            catenary_earthing_parts( 0 ), p2.size(), catenary_earthing_parts( 1 ), list.c_str() );
        for( auto const &l : logs ) { if( l.find( "earthing" ) != std::string::npos ) { std::printf( "    %s\n", l.c_str() ); } }
        // us1: g1 kotwienie 0492 (4430, 4420, 5180), g2-g3 uchwyty, punkt izolujący (5180 x2, 7150); us2: g4-g5 uchwyty, g6 kotwienie 0491
        good = good && p1.size() == 3 && p2.size() == 3 && made[ "6120-01" ] == 4 && made[ "4430-01" ] == 2 && made[ "7150-01" ] == 2
            && made[ "5180-07" ] == 4 && made[ "4720-01" ] == 1 && made[ "5100-01" ] == 2 && made[ "5100-06" ] == 2
            && catenary_earthing_parts( 0 ) == 12 && catenary_earthing_parts( 1 ) == 11
            && std::abs( catenary_earthing_length( 0 ) - 120.0 ) < 0.01;
        // zwiernik na końcu sekcji z kotwieniem (23-0891, Jan 2026-12-05): "holder g6 limiter near" - końcówki 6160-7 i 6161-7, uchwyty
        // 6830 po słupie (najwyżej 7), wpis zapisany; bez wpisu - nic
        {
            auto withlimiter { *catenary_earthing_get( 1 ) };
            catenary::earthing_holder end; end.pole = "g6"; end.limiter = 1;
            withlimiter.set_holder( end );
            catenary::earthing_holder moved; moved.pole = "g5"; moved.jumper_shift = 0.4;
            withlimiter.set_holder( moved );
            auto const from { simulation::State.created.size() };
            catenary_earthing_update( 1, withlimiter );
            std::map<std::string, int> limiterparts;
            for( auto item { from }; item < simulation::State.created.size(); ++item ) {
                auto const &made { simulation::State.created[ item ] };
                for( auto const *part : { "6830-01", "6160-07", "6161-07" } ) {
                    if( made.alive && made.entry.find( std::string( part ) + ".t3d" ) != std::string::npos ) { ++limiterparts[ part ]; }
                }
            }
            auto const written { catenary::write_earthing( *catenary_earthing_get( 1 ) ) };
            std::printf( "  zwiernik: 6830 %d, 6160-7 %d, 6161-7 %d\n", limiterparts[ "6830-01" ], limiterparts[ "6160-07" ], limiterparts[ "6161-07" ] );
            check( limiterparts[ "6830-01" ] >= 3 && limiterparts[ "6830-01" ] <= 7 && limiterparts[ "6160-07" ] == 1 && limiterparts[ "6161-07" ] == 1
                && written.find( "holder g6 limiter near" ) != std::string::npos && written.find( "holder g5 jumper_shift 0.4" ) != std::string::npos,
                "zwiernik 23-0891 na koncu sekcji: koncowki 6160-7 / 6161-7, uchwyty 6830 po slupie, wpis zapisany" );
            withlimiter.set_holder( catenary::earthing_holder { .pole = "g6" } );
            withlimiter.set_holder( catenary::earthing_holder { .pole = "g5" } );
            catenary_earthing_update( 1, withlimiter );
        }
        // przyłącze 13-0885 z modeli (Jan 2026-12-05): zacisk 5630-8 na linie i końcówka 6160-8 na słupie, po jednym na przyłącze
        {
            auto const hooked { CatenaryFittings.point };
            CatenaryFittings.point = []( std::string const &Model, std::string const &Name, glm::dvec3 &Point ) {
                static std::map<std::string, std::map<std::string, glm::dvec3>> const points {
                    { "5630-08", { { "wire_1_end", { -0.06562, 0.0, 0.0 } }, { "wire_2_start", { 0.0, 0.01853, 0.0 } }, { "wire_2_end", { -0.06562, 0.01853, 0.0 } } } },
                    { "6160-08", { { "wire_start", { 0.0, 0.00985, 0.09724 } }, { "wire_end", { 0.0, 0.00985, 0.03648 } } } },
                    { "6161-08", { { "wire_start", { 0.0, 0.011, 0.10524 } }, { "wire_end", { 0.0, 0.011, 0.03648 } } } } };
                for( auto const &model : points ) {
                    if( Model.find( model.first + ".t3d" ) == std::string::npos ) { continue; }
                    auto const found { model.second.find( Name ) };
                    Point = found != model.second.end() ? found->second : glm::dvec3 { 0.0 };
                    return true;
                }
                return false;
            };
            auto const from { simulation::State.created.size() };
            catenary_earthing_update( 1, *catenary_earthing_get( 1 ) );
            catenary_earthing_update( 0, *catenary_earthing_get( 0 ) );
            CatenaryFittings.point = hooked;
            std::size_t clamps { 0 }, lugs { 0 };
            for( auto item { from }; item < simulation::State.created.size(); ++item ) {
                auto const &made { simulation::State.created[ item ] };
                if( false == made.alive ) { continue; }
                if( made.entry.find( "5630-08.t3d" ) != std::string::npos ) { ++clamps; }
                // słupy 161x (Jan 2026-12-05): końcówka ze śrubą 6161-8 na wierzchu w osi słupa
                if( made.entry.find( "6161-08.t3d" ) != std::string::npos ) { ++lugs; }
            }
            std::printf( "    przylacza 13-0885 z modeli: zaciskow 5630-8 %zu, koncowek 6161-8 %zu\n", clamps, lugs );
            good = good && clamps > 0 && clamps == lugs;
        }
        // lina: przęsła g1-g2, g2-g3, g3-g4 (z izolatorem), g4-g5, g5-g6 mają bryłę liny
        good = good && catenary_earthing_holder_text( 0, "g1" ) == "13-0492" && catenary_earthing_holder_text( 1, "g6" ) == "13-0491";
        // następna sekcja z grafu słupów (lista sekcji w edytorze): us2 za us1, za us2 nic; słupy jako indeksy wpisów
        std::printf( "    nastepna: us1 -> %d, us2 -> %d, sciezka us1 %zu\n", catenary_earthing_next( 0 ), catenary_earthing_next( 1 ), catenary_earthing_path( 0 ).size() );
        good = good && catenary_earthing_next( 0 ) == 1 && catenary_earthing_next( 1 ) == -1 && catenary_earthing_path( 0 ).size() == 3;
        // wysięgnik 6130 na słupie końcowym g6: kotwienie na jego końcu, bez uchwytów 5100 na słupie
        {
            auto withArm { *catenary_earthing_get( 1 ) };
            catenary::earthing_holder arm; arm.pole = "g6"; arm.arm = true;
            withArm.set_holder( arm );
            auto const from { simulation::State.created.size() };
            catenary_earthing_update( 1, withArm );
            int brackets { 0 }, arms { 0 };
            for( auto i { from }; i < simulation::State.created.size(); ++i ) {
                auto const &e { simulation::State.created[ i ].entry };
                brackets += ( e.find( "components/5100-" ) != std::string::npos );
                arms += ( e.find( "components/6130-0" ) != std::string::npos && e.find( "components/6130-00" ) == std::string::npos );
            }
            // składa się us2 (6130 na g6, bez uchwytów) i us1 (punkt izolujący na styku; uchwyty 5100 x4 na g1)
            std::printf( "    6130 na koncu us2: uchwytow 5100 %d, wysiegnikow %d, czesci us2 %zu\n", brackets, arms, catenary_earthing_parts( 1 ) );
            good = good && brackets == 4 && arms == 1 && catenary_earthing_parts( 1 ) == 2 + 3 + 4;
        }
        // słup wstawiony do łańcucha między g1 i g2 - sam wchodzi do sekcji us1
        auto extra { entry };
        extra.name = "g1a"; extra.at[ 2 ] = extra.rope[ 2 ] = extra.pole[ 2 ] = 30.0;
        catenary_scene_add( "td_sekcje_test.scm", extra );
        auto chain { *catenary_chain_get( 0 ) };
        chain.suspensions.insert( chain.suspensions.begin() + 1, "g1a" );
        auto const updated { catenary_chain_update( 0, chain ) };
        std::string names;
        for( auto const &n : catenary_earthing_poles( 0 ) ) { names += " " + n; }
        std::printf( "    po wstawieniu slupa (%d, lancuch %zu, plik %s / %s): us1%s\n", updated, catenary_chain_get( 0 )->suspensions.size(),
            catenary_chain_file( 0 ).c_str(), catenary_scene_file_of( catenary_scene_size() - 1 ).c_str(), names.c_str() );
        good = good && updated && catenary_earthing_poles( 0 ).size() == 4 && catenary_earthing_of( catenary_scene_size() - 1 ) == 0;
        // graf słupów pamiętany w scenie poszedł za zmianą łańcucha: us2 dalej za us1, ścieżka us1 ma wstawiony słup
        good = good && catenary_earthing_next( 0 ) == 1 && catenary_earthing_path( 0 ).size() == 4;
        std::remove( "tests/catenary/td_sekcje_test.scm" );
        check( good, "uszynienie: sekcje from-to po lancuchu, kotwienia 0491/0492, punkt izolujacy 0493, slup wstawiony w lancuch" );
    }

    // 6a6b. LPN (użytkownik 2026-11-28): sekcja jak uszynienie z "line AFL6-35"; na każdym słupie model LPN zerem na czubku słupa,
    // na końcach odporowy, w środku przelot; ręcznie odporowy na środkowym słupie (lpn_model) i wyżej o 0,3 m (raise); kable w przęsłach
    {
        std::vector<catenary::suspension> poles;
        for( int k = 0; k < 5; ++k ) {
            auto item { entry };
            item.name = "l" + std::to_string( k + 1 );
            item.at[ 2 ] = item.rope[ 2 ] = item.pole[ 2 ] = 60.0 * k;
            poles.push_back( item );
        }
        catenary::chain line;
        line.name = "nl"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "l1", "l2", "l3", "l4", "l5" };
        catenary::earthing lpn;
        lpn.name = "lpn1"; lpn.line = "AFL6-35"; lpn.from = "l1"; lpn.to = "l5"; lpn.wires = 2;   // 2026-11-29: kable czarne
        catenary::earthing_holder middle; middle.pole = "l3"; middle.lpn_model = "lpn-vp-o-w-01"; middle.raise = 0.3;
        lpn.set_holder( middle );
        // 2026-11-29: wychylny na l2 - pojedyncze C120 w zerze i w pivotach mount_1 / mount_2 (0,40 / 0,80 m niżej)
        catenary::earthing_holder swing; swing.pole = "l2"; swing.lpn_model = "lpn-vw-p-n-06";
        lpn.set_holder( swing );
        // boczne mocowanie (lpn-vw-p-n-01 na l4): C120 w zerze + CXXX z boku wg głębokości słupa, obrócone o 90 stopni, na bocznej ścianie
        catenary::earthing_holder sided; sided.pole = "l4"; sided.lpn_model = "lpn-vw-p-n-01";
        lpn.set_holder( sided );
        std::string text;
        for( auto const &item : poles ) { text += catenary::write_suspension( item ) + "\n"; }
        text += catenary::write_earthing( lpn ) + "\n" + catenary::write_chain( line ) + "\n";
        std::vector<std::string> words; std::istringstream stream { text };
        for( std::string word; stream >> word; ) { words.push_back( word ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( words, "lpn", parsed, problems );
        auto const written { catenary::write_earthing( lpn ) };
        auto good { problems.empty() && parsed.earthings.size() == 1 && catenary::write_earthing( parsed.earthings[ 0 ] ) == written
            && written.find( " holder l3 raise 0.3 lpn_model lpn-vp-o-w-01" ) != std::string::npos
            && written.find( " line AFL6-35 wires black " ) != std::string::npos && parsed.earthings[ 0 ].wires == 2 };
        { std::ofstream out { "tests/catenary/td_lpn_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        auto const before { simulation::State.created.size() };
        cParser directive( "td_lpn_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        std::map<std::string, int> made;
        int onskin { 0 }, attop { 0 }, onface { 0 }, mountskin { 0 }, mountface { 0 };
        std::vector<double> swinglevels;
        double sideat { -1.0 }, sidezero { -1.0 };
        auto sideaway { false };
        std::string sidename;
        for( auto i { before }; i < simulation::State.created.size(); ++i ) {
            auto const &e { simulation::State.created[ i ].entry };
            auto const at { e.find( "siec_trakcyjna/lpn/" ) };
            if( at == std::string::npos ) { continue; }
            auto const file { e.substr( at + 19, e.find( ".t3d" ) - at - 19 ) };
            ++made[ file ];
            // mocowania C120 / C120-59 (1611-11: ceownik 120): na teksturze lpn, zerem w zerze poprzecznika (na ścianie słupa)
            if( file.size() >= 4 && file[ 0 ] == 'c' && std::isdigit( static_cast<unsigned char>( file[ 1 ] ) ) && file.compare( 0, 4, "c120" ) != 0 ) {
                // boczne: na l4 (z = 180), na bocznej ścianie - pół głębokości od osi słupa w poprzek toru
                auto const &p { simulation::State.created[ i ].position };
                sideat = std::abs( p.z - 180.0 ) < 1.0 ? std::abs( p.x - entry.pole[ 0 ] ) : -1.0;
                // wysięgowy domyślnie od toru (użytkownik 2026-11-29 19:02): tor w +X od słupa, boczne mocowanie po stronie ramienia
                sideaway = p.x < entry.pole[ 0 ];
                sidename = file;
                continue;
            }
            if( file.compare( 0, 4, "c120" ) == 0 ) {
                auto const &p { simulation::State.created[ i ].position };
                if( e.find( "siec_trakcyjna/lpn_" ) != std::string::npos ) { ++mountskin; }
                auto const k { std::round( p.z / 60.0 ) };
                if( std::abs( p.z - 180.0 ) > 1.0 && std::abs( std::hypot( p.x - entry.pole[ 0 ], p.z - 60.0 * k ) - 0.06 ) < 1e-3 ) { ++mountface; }
                if( std::abs( p.z - 180.0 ) < 1.0 ) { sidezero = std::abs( p.x - entry.pole[ 0 ] ); }
                if( file == "c120" && std::abs( p.z - 60.0 ) < 1.0 ) { swinglevels.push_back( p.y ); }
                continue;
            }
            if( e.find( "siec_trakcyjna/lpn_" ) != std::string::npos ) { ++onskin; }
            // zero modelu na czubku słupa (1611-11: top 8,2 nad główką szyny 0,2) - ręcznie 0,3 wyżej
            auto const y { simulation::State.created[ i ].position.y };
            if( std::abs( y - 8.418 ) < 1e-3 || std::abs( y - 8.718 ) < 1e-3 ) { ++attop; }
            // zero na ścianie słupa: pół szerokości 1611-11 (0,12 m) od osi słupa wzdłuż toru (2026-11-28); l4 z bocznym mocowaniem przesunięty w bok
            auto const &p { simulation::State.created[ i ].position };
            auto const k { std::round( p.z / 60.0 ) };
            if( std::abs( std::hypot( p.x - entry.pole[ 0 ], p.z - 60.0 * k ) - 0.06 ) < 1e-3 ) { ++onface; }
        }
        std::string list;
        for( auto const &item : made ) { list += " " + item.first + "x" + std::to_string( item.second ); }
        for( auto const &l : logs ) { if( l.find( "earthing" ) != std::string::npos || l.find( "LPN" ) != std::string::npos ) { std::printf( "    %s\n", l.c_str() ); } }
        auto const solids { catenary_chain_span_solids( 0 ) };
        std::sort( swinglevels.begin(), swinglevels.end() );
        // pivot bocznego 1,097 m pod zerem LPN (8,4 nad główką; główka 0,2 nad zerem scenerii) - głębokość 1611-11 tam
        auto const *sidepole { catenary_scene_catalog() != nullptr ? catenary_scene_catalog()->pole( entry.pole_type ) : nullptr };
        auto const sidedepth { sidepole != nullptr ? sidepole->depth( 8.2 - 1.09669 ) : 0.0 };
        // cały poprzecznik w bok (użytkownik 18:44): pivot z modelu 0,1252 od osi siada na ścianie, zero (i C120 w nim) przesunięte o resztę
        auto const shift { 0.12523 - 0.5 * sidedepth };
        std::printf( "  LPN boczne: %s, od osi slupa w poprzek %.4f (chce pol glebokosci %.4f), zero przesuniete w bok %.4f (chce %.4f)\n", sidename.c_str(), sideat,
            0.5 * sidedepth, sidezero, shift );
        auto const sidegood { false == sidename.empty() && std::abs( sideat - 0.5 * sidedepth ) < 2e-3 && std::abs( sidezero - shift ) < 2e-3 && sideaway };
        // wierzch 1611-11: 0,2 (punkt słupa) + top 8,218 (2026-12-06: top = wysokość modelu, wcześniej 8,20)
        double constexpr crest { 0.2 + 8.218 };
        auto const levels { swinglevels.size() == 3 && std::abs( swinglevels[ 2 ] - crest ) < 1e-3 && std::abs( swinglevels[ 1 ] - ( crest - 0.40005 ) ) < 1e-3
            && std::abs( swinglevels[ 0 ] - ( crest - 0.8007 ) ) < 1e-3 };
        std::printf( "  LPN: modele%s, na teksturze lpn %d, na czubku slupa %d, na scianie slupa %d, mocowania na lpn %d / na scianie %d, wychylny %s, bryly przesel %zu\n",
            list.c_str(), onskin, attop, onface, mountskin, mountface, levels ? "w zerze i pivotach" : "ZLE", solids );
        good = good && made[ "lpn-vp-o-n-01" ] == 2 && made[ "lpn-vw-p-n-01" ] == 1 && made[ "lpn-vw-p-n-06" ] == 1 && made[ "lpn-vp-o-w-01" ] == 1
            && onskin == 5 && attop == 5 && onface == 4 && solids > 0
            && made[ "c120-59" ] == 3 && made[ "c120" ] == 4 && mountskin == 7 && mountface == 6 && levels && sidegood;
        std::remove( "tests/catenary/td_lpn_test.scm" );
        check( good, "LPN: sekcja z line AFL6-35, odporowe na koncach, przelot w srodku, recznie odporowy wysoki 0,3 m wyzej, kable w przeslach; mocowania C120-59 / C120 w zerze i pivotach" );
    }

    // 6a6c. LPN z mocowaniem domyślnym od boku (lpn-hw-o-n-01, użytkownik 2026-11-29 18:48): boczny pivot w zerze - bez CXXX na czole,
    // dwa boczne CXXX wg głębokości, zero poprzecznika w osi słupa wzdłuż toru, na bocznej ścianie (pół głębokości w poprzek)
    {
        std::vector<catenary::suspension> poles;
        for( int k = 0; k < 3; ++k ) {
            auto item { entry };
            item.name = "h" + std::to_string( k + 1 );
            item.at[ 2 ] = item.rope[ 2 ] = item.pole[ 2 ] = 60.0 * k;
            poles.push_back( item );
        }
        catenary::chain line;
        line.name = "nh"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "h1", "h2", "h3" };
        catenary::earthing lpn;
        lpn.name = "lpnh"; lpn.line = "AFL6-35"; lpn.from = "h1"; lpn.to = "h3";
        auto good { true };
        for( auto const turned : { false, true } ) {
        catenary::earthing_holder middle; middle.pole = "h2"; middle.lpn_model = "lpn-hw-o-n-01"; middle.away = turned;
        lpn.set_holder( middle );
        std::string text;
        for( auto const &item : poles ) { text += catenary::write_suspension( item ) + "\n"; }
        text += catenary::write_earthing( lpn ) + "\n" + catenary::write_chain( line ) + "\n";
        { std::ofstream out { "tests/catenary/td_lpn_bok_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        auto const before { simulation::State.created.size() };
        cParser directive( "td_lpn_bok_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        int front { 0 }, side { 0 };
        glm::dvec3 zero { 1e9, 0.0, 0.0 };
        for( auto i { before }; i < simulation::State.created.size(); ++i ) {
            auto const &e { simulation::State.created[ i ].entry };
            auto const &p { simulation::State.created[ i ].position };
            if( std::abs( p.z - 60.0 ) > 1.0 || e.find( "siec_trakcyjna/lpn/" ) == std::string::npos ) { continue; }
            if( e.find( "lpn/lpn-hw-o-n-01" ) != std::string::npos ) { zero = p; }
            else if( e.find( "-59.t3d" ) != std::string::npos || e.find( "lpn/c120.t3d" ) != std::string::npos ) { ++front; }
            else if( e.find( "lpn/c" ) != std::string::npos ) { ++side; }
        }
        std::remove( "tests/catenary/td_lpn_bok_test.scm" );
        auto const *pole { catenary_scene_catalog() != nullptr ? catenary_scene_catalog()->pole( entry.pole_type ) : nullptr };
        auto const half { pole != nullptr ? 0.5 * pole->depth( 8.2 ) : 0.0 };
        // domyślnie od toru (tor w +X od słupa): zero na ścianie dalszej od toru; obrócony - na bliższej
        auto const awayside { zero.x < entry.pole[ 0 ] };
        std::printf( "  LPN od boku%s: czolowych %d, bocznych %d, zero wzdluz toru %.4f (chce 0), w poprzek %.4f (chce %.4f), %s toru\n", turned ? " (obrocony)" : "",
            front, side, std::abs( zero.z - 60.0 ), std::abs( zero.x - entry.pole[ 0 ] ), half, awayside ? "od" : "do" );
        good = good && front == 0 && side == 2 && std::abs( zero.z - 60.0 ) < 1e-3 && std::abs( std::abs( zero.x - entry.pole[ 0 ] ) - half ) < 1e-3
            && awayside != turned;
        }
        check( good, "LPN z mocowaniem od boku w zerze: bez czolowego, dwa boczne, zero w osi slupa na bocznej scianie; domyslnie od toru, obrocony do toru" );
    }

    // 6a6d. LPN krańcowy kk (użytkownik 2026-11-29 20:36): jeden model w osi słupa, bez mocowań CXXX; na obu końcach sekcji
    {
        std::vector<catenary::suspension> poles;
        for( int k = 0; k < 3; ++k ) {
            auto item { entry };
            item.name = "k" + std::to_string( k + 1 );
            item.at[ 2 ] = item.rope[ 2 ] = item.pole[ 2 ] = 60.0 * k;
            poles.push_back( item );
        }
        catenary::chain line;
        line.name = "nk"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "k1", "k2", "k3" };
        catenary::earthing lpn;
        lpn.name = "lpnk"; lpn.line = "AFL6-35"; lpn.from = "k1"; lpn.to = "k3";
        for( auto const *name : { "k1", "k3" } ) { catenary::earthing_holder end; end.pole = name; end.lpn_model = "lpn-vp-kk-n-01"; lpn.set_holder( end ); }
        std::string text;
        for( auto const &item : poles ) { text += catenary::write_suspension( item ) + "\n"; }
        text += catenary::write_earthing( lpn ) + "\n" + catenary::write_chain( line ) + "\n";
        { std::ofstream out { "tests/catenary/td_lpn_kk_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        auto const before { simulation::State.created.size() };
        cParser directive( "td_lpn_kk_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        int kk { 0 }, inaxis { 0 }, mounts { 0 };
        for( auto i { before }; i < simulation::State.created.size(); ++i ) {
            auto const &e { simulation::State.created[ i ].entry };
            auto const &p { simulation::State.created[ i ].position };
            if( e.find( "lpn/lpn-vp-kk-n-01" ) != std::string::npos ) {
                ++kk;
                if( std::hypot( p.x - entry.pole[ 0 ], p.z - 60.0 * std::round( p.z / 60.0 ) ) < 1e-3 ) { ++inaxis; }
            }
            else if( e.find( "lpn/c1" ) != std::string::npos && std::abs( p.z - 60.0 ) > 1.0 ) { ++mounts; }
        }
        std::remove( "tests/catenary/td_lpn_kk_test.scm" );
        std::printf( "  LPN kk: modeli %d, w osi slupa %d, mocowan na k1/k3 %d, bryly przesel %zu\n", kk, inaxis, mounts, catenary_chain_span_solids( 0 ) );
        check( kk == 2 && inaxis == 2 && mounts == 0 && catenary_chain_span_solids( 0 ) > 0, "LPN kk: krancowe na koncach sekcji w osi slupa, bez mocowan" );
    }

    // 6a7. przewód wzmacniający (Jan 2026-11-16): sekcja jak uszynienie z "line AFL70" (2026-11-29, wcześniej AFL95); wysięgniki 49xx wg głębokości słupa (1611-11 -> -02),
    // uchwyt na izolatorze 0301 (-05, "new" -> -051), domyślnie od toru; koniec "anchor" = kotwienie 23-0419 (4450, 4710, 7210, 4420, 5180)
    {
        std::vector<catenary::suspension> poles;
        for( int k = 0; k < 4; ++k ) {
            auto item { entry };
            item.name = "f" + std::to_string( k + 1 );
            item.at[ 2 ] = item.rope[ 2 ] = item.pole[ 2 ] = 60.0 * k;
            // f3 na nodze bramki: noga nie nosi wysięgnika przewodu wzmacniającego - 4950 na dźwigarze nad nią (użytkownik 2026-11-16)
            if( k == 2 ) { item.pole_type = "3031-1"; }
            poles.push_back( item );
        }
        catenary::chain line;
        line.name = "nf"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "f1", "f2", "f3", "f4" };
        catenary::earthing feeder;
        feeder.name = "wz1"; feeder.line = "AFL70"; feeder.from = "f1"; feeder.to = "f4"; feeder.start = "anchor";
        catenary::earthing_holder s3; s3.pole = "f3"; s3.feeder_arm = "4930"; s3.fresh = true;
        feeder.set_holder( s3 );
        catenary::earthing_holder s4; s4.pole = "f4"; s4.away = true;
        feeder.set_holder( s4 );
        std::string text;
        for( auto const &item : poles ) { text += catenary::write_suspension( item ) + "\n"; }
        text += catenary::write_earthing( feeder ) + "\n" + catenary::write_chain( line ) + "\n";
        std::vector<std::string> words; std::istringstream stream { text };
        for( std::string word; stream >> word; ) { words.push_back( word ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( words, "wzmacniajacy", parsed, problems );
        auto const written { catenary::write_earthing( feeder ) };
        auto good { problems.empty() && parsed.earthings.size() == 1 && catenary::write_earthing( parsed.earthings[ 0 ] ) == written
            && written.find( " line AFL70 " ) != std::string::npos && written.find( " holder f3 feeder_arm 4930 new" ) != std::string::npos };
        { std::ofstream out { "tests/catenary/td_wzmacniajacy_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        auto const before { simulation::State.created.size() };
        cParser directive( "td_wzmacniajacy_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        std::map<std::string, int> made;
        std::string arm2;
        int onskin { 0 };
        for( auto i { before }; i < simulation::State.created.size(); ++i ) {
            auto const &e { simulation::State.created[ i ].entry };
            auto const at { e.find( "components/" ) };
            if( at == std::string::npos ) { continue; }
            ++made[ e.substr( at + 11, e.find( ".t3d" ) - at - 11 ) ];
            // 49xx i 0301 na teksturze uszynienia
            if( ( e.find( "components/49" ) != std::string::npos || e.find( "components/0301" ) != std::string::npos ) && e.find( "/uszynienia" ) != std::string::npos ) { ++onskin; }
        }
        good = good && onskin == 6;   // 49xx i 0301 (tył 6130-00 osobno)
        std::string list;
        for( auto const &item : made ) { list += " " + item.first + "x" + std::to_string( item.second ); }
        std::printf( "  przewod wzmacniajacy (na teksturze uszynienia %d): %zu slupow, czesci %zu; wstawione:%s\n", onskin, catenary_earthing_poles( 0 ).size(), catenary_earthing_parts( 0 ), list.c_str() );
        for( auto const &l : logs ) { if( l.find( "earthing" ) != std::string::npos ) { std::printf( "    %s\n", l.c_str() ); } }
        std::printf( "    f1 %s, f2 %s, f3 %s, f4 %s\n", catenary_earthing_holder_text( 0, "f1" ).c_str(), catenary_earthing_holder_text( 0, "f2" ).c_str(),
            catenary_earthing_holder_text( 0, "f3" ).c_str(), catenary_earthing_holder_text( 0, "f4" ).c_str() );
        good = good && made[ "4910-02" ] == 2 && made[ "4950-01" ] == 1 && made[ "0301-05" ] == 2 && made[ "0301-051" ] == 1
            && made[ "4450-01" ] == 1 && made[ "4710-01" ] == 1 && made[ "esn_2025" ] == 1 && made[ "4420-01" ] == 1 && made[ "5180-04" ] == 1
            && made[ "6120-01" ] == 0 && made[ "6130-00" ] == 2 && catenary_earthing_holder_text( 0, "f1" ) == "23-0419"
            && catenary_earthing_holder_text( 0, "f3" ) == "4950-01 + 0301-051"
            && catenary_earthing_holder_text( 0, "f2" ) == "4910-02 + 6130-00 + 0301-05";
        // przewód w przęsłach (lina rysowana z przęsłami łańcucha) - przęsło f2-f3 istnieje
        good = good && std::find( mock_span_names.begin(), mock_span_names.end(), std::string( "nf_1" ) ) != mock_span_names.end();
        // sieć rozebrana (2026-11-23): przewód wzmacniający zostaje na słupach, jego lina dalej się rysuje (przęsła - nosiciele)
        {
            auto const before { catenary_chain_span_solids( 0 ) };
            auto stripped { *catenary_chain_get( 0 ) };
            stripped.dismantled = 2;
            catenary_chain_update( 0, stripped );
            auto const after { catenary_chain_span_solids( 0 ) };
            stripped.dismantled = 0;
            catenary_chain_update( 0, stripped );
            std::printf( "  przewod wzmacniajacy na rozkradzionej sieci: bryly przesel %zu -> %zu\n", before, after );
            good = good && before > 0 && after > 0;
        }
        // przewód jako rozdzielczy 3 kV (karta 0639, 2026-11-22): połączenie 0650 łańcucha nf z nim i odłącznik 0651 od łańcucha do niego
        {
            auto joined { *catenary_chain_get( 0 ) };
            catenary::chain::connection connection;
            connection.after = "f2"; connection.card = "0650"; connection.other = "wz1"; connection.at = 5.0;
            joined.connections.push_back( connection );
            auto const createdfrom { simulation::State.created.size() };
            catenary_chain_update( 0, joined );
            auto const triangles { catenary_chain_connections( 0 ) };
            // wz1 to przewód wzmacniający AFL 70: zaciski z kart 23-0621 / 0622 (5400 / 5590 / 5630), nie 6601 / 6605 przewodu rozdzielczego
            std::size_t newclamps { 0 };
            for( auto item { createdfrom }; item < simulation::State.created.size(); ++item ) {
                auto const &made { simulation::State.created[ item ].entry };
                if( made.find( "6601-01" ) != std::string::npos || made.find( "6605-01" ) != std::string::npos ) { ++newclamps; }
            }
            std::printf( "  przewod wzmacniajacy z siecia (0621/0622): zaciskow 6601/6605 %zu (ma byc 0)\n", newclamps );
            good = good && newclamps == 0;
            // modele Jana (2026-12-05) z punktami: 5400 - zero na początku przewodu, tuleja linki 3,9 cm nad nim; 5590 - zero w śrubie,
            // lina 3,05 cm pod nim, tuleja 2,8 cm pod liną; 5630 - zero na początku przewodu, tuleja 1,56 cm nad nim (na AFL obrócony,
            // linka przychodzi z dołu). Punkty w układzie silnika (x = -X, y = Z, z = Y Blendera)
            {
                auto const hooked { CatenaryFittings.point };
                CatenaryFittings.point = []( std::string const &Model, std::string const &Name, glm::dvec3 &Point ) {
                    static std::map<std::string, std::map<std::string, glm::dvec3>> const points {
                        { "5400-06", { { "wire_1_end", { -0.09, 0.0, 0.0 } }, { "wire_2_start", { 0.0, 0.03888, 0.0 } }, { "wire_2_end", { -0.09, 0.03888, 0.0 } } } },
                        { "5590-01", { { "wire_1_start", { 0.045, -0.0305, 0.0 } }, { "wire_1_end", { -0.045, -0.0305, 0.0 } }, { "wire_2_start", { 0.045, -0.0585, 0.0 } }, { "wire_2_end", { -0.045, -0.0585, 0.0 } } } },
                        { "5590-02", { { "wire_1_start", { 0.045, -0.0305, 0.0 } }, { "wire_1_end", { -0.045, -0.0305, 0.0 } }, { "wire_2_start", { 0.045, -0.0585, 0.0 } }, { "wire_2_end", { -0.045, -0.0585, 0.0 } } } },
                        { "5630-05", { { "wire_1_end", { -0.056, 0.0, 0.0 } }, { "wire_2_start", { 0.0, 0.0156, 0.0 } }, { "wire_2_end", { -0.056, 0.0156, 0.0 } } } } };
                    for( auto const &model : points ) {
                        if( Model.find( model.first + ".t3d" ) == std::string::npos ) { continue; }
                        auto const found { model.second.find( Name ) };
                        Point = found != model.second.end() ? found->second : glm::dvec3 { 0.0 };
                        return true;
                    }
                    return false;
                };
                auto const from { simulation::State.created.size() };
                catenary_chain_update( 0, joined );
                catenary_earthing_update( 0, *catenary_earthing_get( 0 ) );
                std::map<std::string, std::vector<glm::dvec3>> placed;
                for( auto item { from }; item < simulation::State.created.size(); ++item ) {
                    auto const &made { simulation::State.created[ item ] };
                    for( auto const *part : { "5400-06", "5590-01", "5590-02", "5630-05" } ) {
                        if( made.alive && made.entry.find( std::string( part ) + ".t3d" ) != std::string::npos ) { placed[ part ].push_back( made.position ); }
                    }
                }
                CatenaryFittings.point = hooked;
                auto const ropes { placed[ "5590-01" ].size() + placed[ "5590-02" ].size() };
                // zero 5590 nad liną: 3,05 cm wyżej niż oś liny, a 5400 na osi przewodu jezdnego - lina co najmniej 0,5 m nad przewodem
                auto const rope { ropes > 0 ? ( placed[ "5590-01" ].empty() ? placed[ "5590-02" ] : placed[ "5590-01" ] ).front() : glm::dvec3 { 0.0 } };
                auto const wire { placed[ "5400-06" ].empty() ? glm::dvec3 { 0.0 } : placed[ "5400-06" ].front() };
                std::printf( "  zaciski z modeli: 5400-06 %zu, 5590 %zu, 5630-05 %zu (polaczenie i koncowka kotwienia); 5590 %.3f nad 5400\n",
                    placed[ "5400-06" ].size(), ropes, placed[ "5630-05" ].size(), rope.y - wire.y );
                good = good && placed[ "5400-06" ].size() >= 1 && ropes == 1 && placed[ "5630-05" ].size() == 2 && rope.y - wire.y > 0.5;
            }
            catenary::disconnector item;
            item.name = "Odr1"; item.card = "0661"; item.from_chain = "nf"; item.from_point = "f2"; item.to_chain = "wz1"; item.to_point = "-";
            auto const index { catenary_disconnector_add( catenary_chain_file( 0 ), item ) };
            auto const assembled { catenary_disconnector_solid_size( index ) };
            item.to_chain = "nf"; item.to_point = "f3";
            catenary_disconnector_update( index, item );
            auto const tochain { catenary_disconnector_solid_size( index ) };
            std::printf( "  przewod rozdzielczy: polaczenie 0650 %zu trojkatow, odlacznik do przewodu %zu (do lancucha %zu)\n", triangles, assembled, tochain );
            good = good && triangles > 0 && assembled > 0 && assembled != tochain;
            catenary_disconnector_remove( index );
        }
        // odłącznik 7430 z modeli (użytkownik 2026-11-29): 0663 - podstawa, kołyska, izolator napędowy; przegub izolatora z kołyską
        // wznosi się przy uszynieniu (34 st.: z 0,136 na 0,277 m nad zerem podstawy), w połowie przy otwartym
        {
            catenary::disconnector item;
            item.name = "Odu1"; item.card = "0663"; item.from_chain = "nf"; item.from_point = "f2"; item.to_chain = "nf"; item.to_point = "f3";
            auto const index { catenary_disconnector_add( catenary_chain_file( 0 ), item ) };
            std::array<double, 3> heights { -1.0, -1.0, -1.0 };
            std::array<int, 3> parts { 0, 0, 0 };
            for( int state = 0; state < 3; ++state ) {
                item.state = state;
                auto const from { simulation::State.created.size() };
                catenary_disconnector_update( index, item );
                for( auto i { from }; i < simulation::State.created.size(); ++i ) {
                    auto const &e { simulation::State.created[ i ].entry };
                    if( e.find( "components/7430-" ) == std::string::npos ) { continue; }
                    ++parts[ state ];
                    if( e.find( "7430-izolator" ) != std::string::npos ) { heights[ state ] = simulation::State.created[ i ].position.y; }
                }
            }
            catenary_disconnector_remove( index );
            auto const rise { heights[ 2 ] - heights[ 0 ] }, half { heights[ 1 ] - heights[ 0 ] };
            std::printf( "  odlacznik 7430: czesci %d/%d/%d, przegub izolatora wyzej przy otwartym %.3f, przy uszynionym %.3f (chce ok. 0,142)\n",
                parts[ 0 ], parts[ 1 ], parts[ 2 ], half, rise );
            good = good && parts[ 0 ] == 3 && parts[ 1 ] == 3 && parts[ 2 ] == 3 && std::abs( rise - 0.1418 ) < 0.003 && half > 0.03 && half < rise;
        }
        std::remove( "tests/catenary/td_wzmacniajacy_test.scm" );
        check( good, "przewod wzmacniajacy: sekcja z line AFL70, wysiegniki 49xx wg glebokosci, izolatory 0301, kotwienie 23-0419" );
    }

    // 6a8. przewód wzmacniający - izolator obrotowy 0301 odciągnięty przez przewód (zdjęcie użytkownika 2026-11-16): na prostej przy równych
    // przęsłach wszystkie izolatory jednakowo (pionowo), na łuku (środkowy słup przesunięty w bok) izolator na nim odchylony do środka łuku;
    // końce sekcji bez kotwienia (jeden sąsiad) - pionowo
    {
        auto const insulators = [ & ]( double const Bend ) {
            std::vector<catenary::suspension> poles;
            for( int k = 0; k < 5; ++k ) {
                auto item { entry };
                item.name = "g" + std::to_string( k + 1 );
                item.at[ 2 ] = item.rope[ 2 ] = item.pole[ 2 ] = 60.0 * k;
                if( k == 2 ) { item.at[ 0 ] += Bend; item.rope[ 0 ] += Bend; item.pole[ 0 ] += Bend; }
                poles.push_back( item );
            }
            catenary::chain line;
            line.name = "ng"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "g1", "g2", "g3", "g4", "g5" };
            catenary::earthing feeder;
            feeder.name = "wz2"; feeder.line = "AFL185"; feeder.from = "g1"; feeder.to = "g5";
            std::string text;
            for( auto const &item : poles ) { text += catenary::write_suspension( item ) + "\n"; }
            text += catenary::write_earthing( feeder ) + "\n" + catenary::write_chain( line ) + "\n";
            { std::ofstream out { "tests/catenary/td_wzm_luk_test.scm", std::ios::binary }; out << text; }
            catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
            auto const before { simulation::State.created.size() };
            cParser directive( "td_wzm_luk_test.scm endcatenary" );
            catenary_scene_load( directive );
            catenary_scene_resolve();
            std::vector<std::string> angles;   // kąty 0301 po kolei (słupy g1..g5)
            for( auto i { before }; i < simulation::State.created.size(); ++i ) {
                auto const &e { simulation::State.created[ i ].entry };
                if( e.find( "components/0301" ) == std::string::npos ) { continue; }
                auto const at { e.find( " angles " ) };
                angles.push_back( at == std::string::npos ? std::string() : e.substr( at + 8, e.find( " endmodel" ) - at - 8 ) );
            }
            std::remove( "tests/catenary/td_wzm_luk_test.scm" );
            return angles;
        };
        auto const straight { insulators( 0.0 ) }, bent { insulators( 4.0 ) };
        auto good { straight.size() == 5 && bent.size() == 5 };
        if( good ) {
            for( auto const &a : straight ) { good = good && a == straight[ 0 ]; }
            good = good && bent[ 0 ] == straight[ 0 ] && bent[ 4 ] == straight[ 4 ] && bent[ 2 ] != straight[ 2 ] && bent[ 1 ] != straight[ 1 ];
        }
        std::printf( "  0301 na prostej: %s | na luku: g2 %s, g3 %s\n", straight.empty() ? "-" : straight[ 0 ].c_str(),
            bent.size() > 1 ? bent[ 1 ].c_str() : "-", bent.size() > 2 ? bent[ 2 ].c_str() : "-" );
        check( good, "przewod wzmacniajacy: izolator 0301 odciagniety przez przewod na luku, na prostej i na koncach pionowo" );
    }

    // 6a9. uszynienie przez bramkę (użytkownik 2026-11-16): uchwyt 6840 przypięty do dźwigara, nie do zwisu - domyślnie 1 m od skraju
    // bliższego poprzedniemu słupowi sekcji, "shift" - odległość wzdłuż dźwigara od końca przy słupie 0; przy skośnym dźwigarze na jego osi
    {
        catenary::gantry gate;
        gate.name = "gb"; gate.beam = "E100"; gate.side = -1; gate.high = true;
        gate.masts[ 0 ] = "3031-1"; gate.masts[ 1 ] = "3032-1";
        gate.points[ 0 ][ 0 ] = -3.0; gate.points[ 0 ][ 1 ] = 0.2; gate.points[ 0 ][ 2 ] = 100.0;
        gate.points[ 1 ][ 0 ] = 6.992; gate.points[ 1 ][ 1 ] = 0.2; gate.points[ 1 ][ 2 ] = 100.3;
        auto p1 { entry }, p3 { entry };
        p1.name = "gp1"; p3.name = "gp3";
        p1.at[ 2 ] = p1.rope[ 2 ] = p1.pole[ 2 ] = 40.0; p3.at[ 2 ] = p3.rope[ 2 ] = p3.pole[ 2 ] = 160.0;
        catenary::suspension drop;
        drop.name = "gd"; drop.card = 1112; drop.execution = 1; drop.range_max = 1000;
        drop.has_at = true; drop.at[ 0 ] = 0.687; drop.at[ 1 ] = 5.8; drop.at[ 2 ] = 100.0 + 0.3 * ( -1.313 + 3.0 ) / 9.992;
        drop.has_rope = true; drop.rope[ 0 ] = 0.687; drop.rope[ 1 ] = 7.5; drop.rope[ 2 ] = drop.at[ 2 ];
        drop.has_pole = true; drop.pole_type = "4850-3"; drop.pole[ 0 ] = -1.313; drop.pole[ 1 ] = 0.2 + 7.75; drop.pole[ 2 ] = drop.at[ 2 ];
        catenary::chain line;
        line.name = "ng"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "gp1", "gd", "gp3" };
        auto const run = [ & ]( double const Shift ) {
            catenary::earthing section;
            section.name = "ug"; section.from = "gp1"; section.to = "gp3";
            if( Shift > 0.0 ) { catenary::earthing_holder holder; holder.pole = "gd"; holder.shift = Shift; section.set_holder( holder ); }
            std::string text { catenary::write_gantry( gate ) + "\n" };
            for( auto const *item : { &p1, &drop, &p3 } ) { text += catenary::write_suspension( *item ) + "\n"; }
            text += catenary::write_chain( line ) + "\n" + catenary::write_earthing( section ) + "\n";
            { std::ofstream out { "tests/catenary/td_uszynienie_bramka_test.scm", std::ios::binary }; out << text; }
            catenary_scene_clear(); errors.clear(); logs.clear();
            auto const from { simulation::State.created.size() };
            cParser directive( "td_uszynienie_bramka_test.scm endcatenary" );
            catenary_scene_load( directive );
            catenary_scene_resolve();
            glm::dvec3 at { 1e9, 0.0, 0.0 };
            for( auto i { from }; i < simulation::State.created.size(); ++i ) {
                if( simulation::State.created[ i ].entry.find( "components/6840" ) != std::string::npos ) { at = simulation::State.created[ i ].position; }
            }
            std::remove( "tests/catenary/td_uszynienie_bramka_test.scm" );
            return at;
        };
        // koniec dźwigara przy słupie 0: ściana słupa (offset 0,121 wzdłuż dźwigara)
        auto const length { std::hypot( 9.992, 0.3 ) };
        auto const onbeam = [ & ]( double const Along ) {
            auto const t { ( 0.121 + Along ) / length };
            return glm::dvec3 { -3.0 + 9.992 * t, 0.0, 100.0 + 0.3 * t };
        };
        auto const auto_spot { run( 0.0 ) }, moved { run( 5.0 ) };
        auto const want_auto { onbeam( 1.0 ) }, want_moved { onbeam( 5.0 ) };
        std::printf( "  6840 na bramce: samo %.3f %.3f (chce %.3f %.3f), shift 5 m %.3f %.3f (chce %.3f %.3f)\n", auto_spot.x, auto_spot.z, want_auto.x, want_auto.z,
            moved.x, moved.z, want_moved.x, want_moved.z );
        auto const close = []( glm::dvec3 const &A, glm::dvec3 const &B ) { return std::hypot( A.x - B.x, A.z - B.z ) < 0.02; };
        check( close( auto_spot, want_auto ) && close( moved, want_moved ), "uszynienie na bramce: uchwyt na dzwigarze 1 m od skraju przy poprzednim slupie, shift od slupa 0, po osi skosnego dzwigara" );

        // LPN przez tę samą bramkę (użytkownik 2026-11-29): prosty na 4870-lpn w zerze poprzecznika, punkt "mount" mocowania na górze dźwigara
        // (zero zwisu + 0,90) w tym samym miejscu co 6840; wychylny na bramce - nie (do logu)
        auto const lpnrun = [ & ]( std::string const &Model, glm::dvec3 &Lpn, glm::dvec3 &Holder ) {
            catenary::earthing section;
            section.name = "lg"; section.line = "AFL6-35"; section.from = "gp1"; section.to = "gp3";
            if( false == Model.empty() ) { catenary::earthing_holder holder; holder.pole = "gd"; holder.lpn_model = Model; section.set_holder( holder ); }
            std::string text { catenary::write_gantry( gate ) + "\n" };
            for( auto const *item : { &p1, &drop, &p3 } ) { text += catenary::write_suspension( *item ) + "\n"; }
            text += catenary::write_chain( line ) + "\n" + catenary::write_earthing( section ) + "\n";
            { std::ofstream out { "tests/catenary/td_lpn_bramka_test.scm", std::ios::binary }; out << text; }
            catenary_scene_clear(); errors.clear(); logs.clear();
            auto const from { simulation::State.created.size() };
            cParser directive( "td_lpn_bramka_test.scm endcatenary" );
            catenary_scene_load( directive );
            catenary_scene_resolve();
            Lpn = Holder = glm::dvec3 { 1e9, 0.0, 0.0 };
            for( auto i { from }; i < simulation::State.created.size(); ++i ) {
                auto const &e { simulation::State.created[ i ].entry };
                auto const &p { simulation::State.created[ i ].position };
                if( e.find( "lpn/4870-lpn.t3d" ) != std::string::npos ) { Holder = p; }
                // poprzecznik na zwisie: ten między słupami (z = 100)
                if( e.find( "lpn/lpn-v" ) != std::string::npos && std::abs( p.z - 100.0 ) < 5.0 ) { Lpn = p; }
            }
            std::remove( "tests/catenary/td_lpn_bramka_test.scm" );
        };
        glm::dvec3 lpn, holder;
        lpnrun( "", lpn, holder );
        auto const top { drop.pole[ 1 ] + 0.90 };
        auto const plan { std::hypot( lpn.x - want_auto.x, lpn.z - want_auto.z ) };
        std::printf( "  LPN na bramce: poprzecznik %.3f %.3f %.3f, 4870-lpn %.3f %.3f %.3f, od miejsca 6840 w planie %.3f (chce 0,110), nad gora dzwigara %.3f (chce 0,885)\n",
            lpn.x, lpn.y, lpn.z, holder.x, holder.y, holder.z, plan, lpn.y - top );
        auto lpngood { glm::length( lpn - holder ) < 1e-3 && std::abs( plan - 0.11 ) < 0.02 && std::abs( lpn.y - top - 0.885 ) < 1e-3 };
        lpnrun( "lpn-vw-p-n-06", lpn, holder );
        auto const refused { std::any_of( logs.begin(), logs.end(), []( std::string const &L ) { return L.find( "doesn't go on a gantry" ) != std::string::npos; } ) };
        lpngood = lpngood && refused && holder.x > 1e8;
        check( lpngood, "LPN na bramce: prosty na 4870-lpn w zerze, mount na gorze dzwigara w miejscu 6840; wychylny na bramce odrzucony" );
    }

    // 6a5. uszynienie przez słup z kilkoma wysięgnikami (para rozstawionych + trzeci w osi słupa): jeden uchwyt na słup, obrócony
    // jak słup (płaszczyzna przez konsolę), nie w stronę rozstawionych wysięgników
    {
        auto a { entry }, b { entry }, c { entry }, d { entry };
        a.name = "r1"; b.name = "r2"; c.name = "r3"; d.name = "r4";
        for( auto *item : { &a, &b, &c } ) { item->pole[ 2 ] = 0.0; }
        a.at[ 2 ] = a.rope[ 2 ] = -1.2; b.at[ 2 ] = b.rope[ 2 ] = 1.2; c.at[ 2 ] = c.rope[ 2 ] = 0.0;
        a.umbrella = b.umbrella = "rp";
        a.has_spread = b.has_spread = true;
        a.spread[ 0 ] = b.spread[ 0 ] = -2.313; a.spread[ 1 ] = b.spread[ 1 ] = 0.2; a.spread[ 2 ] = -1.2; b.spread[ 2 ] = 1.2;
        c.shared_pole = true;
        d.at[ 2 ] = d.rope[ 2 ] = d.pole[ 2 ] = 60.0;
        catenary::chain line;
        line.name = "nr"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "r1", "r4" };
        catenary::earthing earth;
        earth.name = "u1"; earth.poles = { "r1", "r2", "r3", "r4" };
        std::string text;
        for( auto const *item : { &a, &b, &c, &d } ) { text += catenary::write_suspension( *item ) + "\n"; }
        text += catenary::write_chain( line ) + "\n" + catenary::write_earthing( earth ) + "\n";
        { std::ofstream out { "tests/catenary/td_uszynienie2_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        auto const before { simulation::State.created.size() };
        cParser directive( "td_uszynienie2_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        std::vector<std::string> angles;
        for( auto i { before }; i < simulation::State.created.size(); ++i ) {
            auto const &text { simulation::State.created[ i ].entry };
            if( text.find( "components/6120-01.t3d" ) == std::string::npos ) { continue; }
            auto const at { text.find( " angles " ) };
            angles.push_back( at == std::string::npos ? std::string() : text.substr( at, text.find( " endmodel" ) - at ) );
        }
        std::printf( "  uszynienie na slupie z kilkoma wysiegnikami: uchwytow %zu, czesci %zu\n", angles.size(), catenary_earthing_parts( 0 ) );
        for( auto const &item : angles ) { std::printf( "   %s\n", item.c_str() ); }
        // lina w przęśle r1-r4 (para rozstawionych to jeden słup)
        auto const rope { std::find( mock_span_names.begin(), mock_span_names.end(), std::string( "nr_1" ) ) != mock_span_names.end() };
        auto const good { angles.size() == 2 && catenary_earthing_parts( 0 ) == 2 && angles[ 0 ] == angles[ 1 ] && rope };
        std::remove( "tests/catenary/td_uszynienie2_test.scm" );
        check( good, "uszynienie: jeden uchwyt na slup z kilkoma wysiegnikami, obrot slupa" );
    }

    // 6a6. druga sieć wysięgnika 102x (dwie sieci w przęśle naprężenia): łańcuch "nb" idzie przez drugi przewód i drugą linę
    // wysięgnika s2, który składa łańcuch "na"; zapis i odczyt "second_net"
    {
        auto a { entry }, b { entry }, c { entry }, d { entry }, f { entry };
        a.name = "s1"; b.name = "s2"; c.name = "s3"; d.name = "s4"; f.name = "s5";
        b.card = 1024; b.execution = 1; b.has_rope = false;
        for( auto *item : { &a, &d } ) { item->at[ 2 ] = item->rope[ 2 ] = item->pole[ 2 ] = 40.0; }
        for( auto *item : { &c, &f } ) { item->at[ 2 ] = item->rope[ 2 ] = item->pole[ 2 ] = 160.0; }
        d.at[ 0 ] = d.rope[ 0 ] = f.at[ 0 ] = f.rope[ 0 ] = 0.5; d.pole[ 0 ] = f.pole[ 0 ] = -2.5;
        d.pole[ 2 ] += 3.0; f.pole[ 2 ] += 3.0;
        catenary::chain one, two;
        one.name = "na"; one.power = "pwr01"; one.type = "C120-2C"; one.suspensions = { "s1", "s2", "s3" };
        two.name = "nb"; two.power = "pwr01"; two.type = "C120-2C"; two.suspensions = { "s4", "s2", "s5" }; two.second_net = { "s2" };
        auto const written { catenary::write_chain( two ) };
        std::string text;
        for( auto const *item : { &a, &b, &c, &d, &f } ) { text += catenary::write_suspension( *item ) + "\n"; }
        text += catenary::write_chain( one ) + "\n" + written + "\n";
        std::vector<std::string> tokens; std::istringstream words { text };
        for( std::string word; words >> word; ) { tokens.push_back( word ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "druga_siec", parsed, problems );
        auto good { problems.empty() && parsed.chains.size() == 2 && catenary::write_chain( parsed.chains.back() ) == written && written.find( " second_net s2" ) != std::string::npos };
        { std::ofstream out { "tests/catenary/td_druga_siec_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        cParser directive( "td_druga_siec_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        std::size_t s2 { catenary_scene_size() };
        for( std::size_t index = 0; index < catenary_scene_size(); ++index ) { if( catenary_scene_get( index ) != nullptr && catenary_scene_get( index )->name == "s2" ) { s2 = index; } }
        double wire[ 3 ], rope[ 3 ];
        bool hasrope { false };
        auto const net { catenary_scene_second_net( s2, wire, rope, hasrope ) };
        // przęsło nb_1 (s4 - s2) kończy się w drugim przewodzie, na_1 (s1 - s2) w pierwszym
        auto const body = [ & ]( std::string const &Name ) {
            for( std::size_t k = mock_span_names.size(); k-- > 0; ) { if( mock_span_names[ k ] == Name ) { return mock_span_bodies[ k ]; } }
            return std::string();
        };
        std::istringstream first { body( "na_1" ) }, second { body( "nb_1" ) };
        std::string skip;
        std::getline( first, skip ); std::getline( second, skip );
        double ax, ay, az, bx, by, bz, wa[ 3 ], wb[ 3 ];
        first >> ax >> ay >> az >> wa[ 0 ] >> wa[ 1 ] >> wa[ 2 ];
        second >> bx >> by >> bz >> wb[ 0 ] >> wb[ 1 ] >> wb[ 2 ];
        std::printf( "  druga siec: %d (lina %d), przewod B %.3f %.3f %.3f, na_1 konczy %.3f %.3f, nb_1 konczy %.3f %.3f, lancuch %d\n", net ? 1 : 0, hasrope ? 1 : 0,
            wire[ 0 ], wire[ 1 ], wire[ 2 ], wa[ 0 ], wa[ 1 ], wb[ 0 ], wb[ 1 ], catenary_scene_second_net_chain( s2 ) );
        for( auto const &e : errors ) { std::printf( "    blad: %s\n", e.c_str() ); }
        // 102x trzyma tylko drugą linę: przewód B idzie prosto od s4 do s5 (x 0,5), lina B przez drugi uchwyt liny
        std::string line;
        std::istringstream third { body( "nb_1" ) };
        std::getline( third, skip );
        double r[ 6 ];
        third >> r[ 0 ] >> r[ 0 ] >> r[ 0 ] >> r[ 0 ] >> r[ 0 ] >> r[ 0 ] >> r[ 0 ] >> r[ 0 ] >> r[ 0 ] >> r[ 3 ] >> r[ 4 ] >> r[ 5 ];
        std::printf( "  nb_1 lina konczy %.3f %.3f (uchwyt B %.3f %.3f)\n", r[ 3 ], r[ 4 ], rope[ 0 ], rope[ 1 ] );
        good = good && net && hasrope && std::abs( wb[ 0 ] - 0.5 ) < 0.002 && std::abs( wa[ 0 ] - 0.687 ) < 0.002 && std::abs( r[ 3 ] - rope[ 0 ] ) < 0.002 && std::abs( r[ 4 ] - rope[ 1 ] ) < 0.002
            && catenary_scene_second_net_chain( s2 ) == 1;
        check( good, "druga siec 102x: lina nb przez druga line wysiegnika, przewod nb prosto miedzy slupami B, zapis i odczyt" );
        // sieci z jednym przewodem (C95-C): każda ma swój uchwyt przewodu na 102x (A - wire_a 0,04 od słupa, B - wire_b)
        {
            auto onea { one }, twob { two };
            onea.type = twob.type = "C95-C";
            std::string single;
            for( auto const *item : { &a, &b, &c, &d, &f } ) { single += catenary::write_suspension( *item ) + "\n"; }
            single += catenary::write_chain( onea ) + "\n" + catenary::write_chain( twob ) + "\n";
            { std::ofstream out { "tests/catenary/td_druga_siec_test.scm", std::ios::binary }; out << single; }
            catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
            cParser again( "td_druga_siec_test.scm endcatenary" );
            catenary_scene_load( again );
            catenary_scene_resolve();
            std::istringstream ia { body( "na_1" ) }, ib { body( "nb_1" ) };
            std::getline( ia, skip ); std::getline( ib, skip );
            ia >> ax >> ay >> az >> wa[ 0 ] >> wa[ 1 ] >> wa[ 2 ];
            ib >> bx >> by >> bz >> wb[ 0 ] >> wb[ 1 ] >> wb[ 2 ];
            std::printf( "  jeden przewod: na_1 konczy %.3f, nb_1 konczy %.3f\n", wa[ 0 ], wb[ 0 ] );
            check( std::abs( wa[ 0 ] - 0.647 ) < 0.002 && std::abs( wb[ 0 ] - 0.727 ) < 0.002, "druga siec 102x przy sieciach z jednym przewodem: kazda w swoim uchwycie przewodu" );
        }
        std::remove( "tests/catenary/td_druga_siec_test.scm" );
    }

    // 6a3. izolator sekcyjny w połowie przęsła za i2: zapis i odczyt, przęsła za nim z jego zasilacza
    {
        auto a { entry }, b { entry }, c { entry }, d { entry };
        a.name = "i1"; b.name = "i2"; c.name = "i3"; d.name = "i4";
        b.at[ 2 ] = b.rope[ 2 ] = b.pole[ 2 ] = 60.0; c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 120.0; d.at[ 2 ] = d.rope[ 2 ] = d.pole[ 2 ] = 180.0;
        catenary::chain line;
        line.name = "ni"; line.power = "pwr01"; line.type = "C120-2C"; line.suspensions = { "i1", "i2", "i3", "i4" };
        line.insulators.push_back( { "i2", "ceramic", "pwr09", 12.5 } );
        auto const written { catenary::write_chain( line ) };
        std::string text;
        for( auto const *item : { &a, &b, &c, &d } ) { text += catenary::write_suspension( *item ) + "\n"; }
        text += written + "\n";
        std::vector<std::string> tokens; std::istringstream words { text };
        for( std::string word; words >> word; ) { tokens.push_back( word ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "izolator", parsed, problems );
        auto good { problems.empty() && parsed.chains.size() == 1 && catenary::write_chain( parsed.chains.front() ) == written && written.find( " insulator i2 ceramic pwr09" ) != std::string::npos };
        { std::ofstream out { "tests/catenary/td_izolator_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        auto const madefrom { simulation::State.created.size() };
        cParser directive( "td_izolator_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        // stary izolator (ceramic, karta 23-0436): 7230-01 w przewodzie, 7210-01 w linie nośnej, nic więcej (modele 2026-11-16)
        std::map<std::string, int> sectionparts;
        for( auto i { madefrom }; i < simulation::State.created.size(); ++i ) {
            for( auto const *name : { "7230-01", "7210-01", "esn_2025", "5120-01", "7500-01", "7500-02" } ) {
                if( simulation::State.created[ i ].entry.find( std::string( "components/" ) + name + ".t3d" ) != std::string::npos ) { ++sectionparts[ name ]; }
            }
        }
        std::printf( "  izolator sekcyjny ceramic: 7230 %d, 7210 %d, esn_2025 %d, 5120 %d\n", sectionparts[ "7230-01" ], sectionparts[ "7210-01" ], sectionparts[ "esn_2025" ], sectionparts[ "5120-01" ] );
        good = good && sectionparts[ "7230-01" ] == 1 && sectionparts[ "7210-01" ] == 1 && sectionparts[ "esn_2025" ] == 0 && sectionparts[ "5120-01" ] == 0 && sectionparts[ "7500-01" ] == 0;
        good = good && mock_span_bodies.size() == 3 && mock_span_bodies[ 0 ].find( "pwr01" ) == 0 && mock_span_bodies[ 1 ].find( "pwr01" ) == 0 && mock_span_bodies[ 2 ].find( "pwr09" ) == 0 && errors.empty();
        // przęsło z izolatorem: przewody i lina nie rysowane w jego miejscu (dopisek "gap"), inne przęsła bez przerwy
        {
            auto const &body { mock_span_bodies[ 1 ] };
            auto const at { body.find( " gap contact " ) };
            double c0 { 0.0 }, c1 { 0.0 }, m0 { 0.0 }, m1 { 0.0 };
            if( at != std::string::npos ) {
                std::istringstream gap { body.substr( at + 13 ) };
                std::string word;
                gap >> c0 >> c1 >> word >> word >> m0 >> m1;
            }
            std::printf( "  przerwa: przewody %.3f-%.3f, lina %.3f-%.3f\n", c0, c1, m0, m1 );
            // 7230 1,00 m, 7210 1,10 m wokół 12,5 m od i2
            good = good && at != std::string::npos && std::abs( c0 - 12.0 ) < 0.01 && std::abs( c1 - 13.0 ) < 0.01 && std::abs( m0 - 11.95 ) < 0.01 && std::abs( m1 - 13.05 ) < 0.01
                && mock_span_bodies[ 0 ].find( " gap " ) == std::string::npos && mock_span_bodies[ 2 ].find( " gap " ) == std::string::npos;
        }
        // żywiczny (karta 0439): 7500-02 (dwa przewody C120-2C), w linie nośnej 7150 z dwoma zaciskami 5120
        {
            auto changed { *catenary_chain_get( 0 ) };
            changed.insulators.front().kind = "resin";
            auto const from { simulation::State.created.size() };
            catenary_chain_update( 0, changed );
            std::map<std::string, int> resin;
            for( auto i { from }; i < simulation::State.created.size(); ++i ) {
                for( auto const *name : { "7500-02", "7150-01", "5120-01", "7230-01" } ) {
                    if( simulation::State.created[ i ].entry.find( std::string( "components/" ) + name + ".t3d" ) != std::string::npos ) { ++resin[ name ]; }
                }
            }
            std::printf( "  izolator sekcyjny resin: 7500-02 %d, 7150 %d, 5120 %d\n", resin[ "7500-02" ], resin[ "7150-01" ], resin[ "5120-01" ] );
            good = good && resin[ "7500-02" ] == 1 && resin[ "7150-01" ] == 1 && resin[ "5120-01" ] == 2 && resin[ "7230-01" ] == 0;
        }
        // znacznik izolatora (widok i klik w edytorze, 2026-11-21): w środku izolatora na przewodzie, 12,5 m w planie od i2
        {
            auto const marks { catenary_chain_insulators( 0 ) };
            double distance { -1.0 }, height { 0.0 };
            for( std::size_t index = 0; index < catenary_scene_size(); ++index ) {
                auto const *data { catenary_scene_get( index ) };
                if( data == nullptr || data->name != "i2" || marks.empty() ) { continue; }
                distance = std::hypot( marks.front().point[ 0 ] - data->at[ 0 ], marks.front().point[ 2 ] - data->at[ 2 ] );
                height = marks.front().point[ 1 ] - data->at[ 1 ];
            }
            std::printf( "  znacznik izolatora: %.3f m w planie od i2, %.3f m nad przewodem przy i2\n", distance, height );
            check( std::abs( distance - 12.5 ) < 0.05 && std::abs( height ) < 0.3, "izolator sekcyjny: znacznik w srodku izolatora na przewodzie" );
        }
        // odłącznik przez izolator (2026-11-21): końce przęseł po obu stronach przerwy, zapis i odczyt wpisu, przełączenie po nazwie
        {
            auto const *chain { catenary_chain_get( 0 ) };
            catenary::disconnector item;
            item.name = "Od19";
            item.number = "19";
            item.from_chain = chain->name;
            item.from_point = "i2";
            auto const listed { std::find( chain->suspensions.begin(), chain->suspensions.end(), std::string( "i2" ) ) };
            item.to_chain = chain->name;
            item.to_point = ( listed != chain->suspensions.end() && listed + 1 != chain->suspensions.end() ) ? *( listed + 1 ) : std::string();
            auto const index { catenary_disconnector_add( catenary_chain_file( 0 ), item ) };
            TTraction *from { nullptr }, *to { nullptr };
            int fromend { -1 }, toend { -1 };
            auto const ends { catenary_disconnector_ends( index, from, fromend, to, toend ) };
            auto const written { catenary::write_disconnector( item ) };
            std::vector<std::string> tokens; std::istringstream words { written }; for( std::string w; words >> w; ) { tokens.push_back( w ); }
            catenary::suspension_file parsed; std::vector<std::string> problems;
            catenary::parse_suspensions( tokens, "odlacznik", parsed, problems );
            auto const generation { catenary_disconnector_generation() };
            auto const switched { catenary_disconnector_switch( "od19", 2 ) && catenary_disconnector_get( index )->state == 2 && catenary_disconnector_generation() > generation };
            std::printf( "  odlacznik: %s\n", written.c_str() );
            check( ends && from != nullptr && to != nullptr && from != to && fromend == 0 && toend == 0 && problems.empty() && parsed.disconnectors.size() == 1
                && catenary::write_disconnector( parsed.disconnectors.front() ) == written && switched, "odlacznik przez izolator: konce przesel, zapis, przelaczenie eventem" );
            // zespół 0661 (zaślepka) i linki 0641 do obu stron; bez karty - nic; kabel zasilacza (0655)
            auto const without { catenary_disconnector_solid_size( index ) };
            auto carded { *catenary_disconnector_get( index ) };
            carded.card = "0661";
            catenary_disconnector_update( index, carded );
            auto const assembled { catenary_disconnector_solid_size( index ) };
            carded.card = "0664"; carded.to_chain = "cable"; carded.to_point = "-";
            catenary_disconnector_update( index, carded );
            auto const cabled { catenary_disconnector_solid_size( index ) };
            auto const cardtext { catenary::write_disconnector( carded ) };
            std::printf( "  odlacznik z karta: bez karty %zu, 0661 %zu, 0664 z kablem %zu trojkatow; %s\n", without, assembled, cabled, cardtext.c_str() );
            check( without == 0 && assembled > 100 && cabled > 50 && cardtext.find( " card 0664" ) != std::string::npos, "odlacznik: zaslepka zespolu 0661/0664, linki do lancuchow, kabel zasilacza" );
            // animacja przełączenia: stan od razu, kołyska dochodzi w 1,5 s (z uszynionego do zamkniętego: cała droga)
            auto const toggled { catenary_disconnector_switch( "od19", 0 ) && catenary_disconnector_get( index )->state == 0 };
            auto const half { catenary_disconnector_animate( 0.5 ) };
            auto const more { catenary_disconnector_animate( 0.5 ) };
            auto const done { catenary_disconnector_animate( 1.0 ) };
            auto const idle { catenary_disconnector_animate( 1.0 ) };
            std::printf( "  odlacznik animacja: w ruchu %zu, %zu, po 2 s %zu, potem %zu\n", half, more, done, idle );
            check( toggled && half == 1 && more == 1 && done == 0 && idle == 0, "odlacznik: przelaczenie od razu, animacja kolyski 1,5 s" );
            catenary_disconnector_remove( index );
        }
        std::remove( "tests/catenary/td_izolator_test.scm" );
        check( good, "izolator sekcyjny: zapis i odczyt, przesla za nim zasila jego zasilacz" );
    }

    // 6a'. kotwienia środkowe 0418 (jednostronna izolacja) i 0416 (do dźwigara bramki: środkowe podwieszenie na zwisie)
    for( auto const *card : { "0418", "0416", "tee" } ) {
        auto a { entry }, b { entry }, c { entry };
        a.name = "n1"; b.name = "n2"; c.name = "n3";
        // wysięgnik teowy (121) na słupie środkowym: lina kotwienia przez obejmę, bez zacisków 1 m
        auto const tee { std::string( card ) == "tee" };
        if( tee ) { b.card = 121; b.execution = 3; card = "0406"; }
        b.at[ 2 ] = b.rope[ 2 ] = b.pole[ 2 ] = 160.247;
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 220.247;
        if( std::string( card ) == "0416" ) { b.pole_type = "4850-3"; b.pole[ 0 ] = 1.2; b.pole[ 1 ] = 8.6; b.skin = "bramki/test_bramka"; }
        catenary::chain line;
        line.name = "ln"; line.power = "pwr01"; line.type = "C120-2C"; line.middle = "n2"; line.middle_device = card;
        line.suspensions = { "n1", "n2", "n3" };
        std::string text { catenary::write_suspension( a ) + "\n" + catenary::write_suspension( b ) + "\n" + catenary::write_suspension( c ) + "\n" + catenary::write_chain( line ) + "\n" };
        { std::ofstream out { "tests/catenary/td_srodek2_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        cParser directive( "td_srodek2_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        std::size_t parts { 0 }, triangles { 0 };
        auto const built { catenary_chain_middle( 0, parts, triangles ) };
        auto middleerrors { 0 };
        for( auto const &error : errors ) { if( error.find( "middle" ) != std::string::npos ) { ++middleerrors; std::printf( "    %s\n", error.c_str() ); } }
        std::printf( "  kotwienie srodkowe %s%s: czesci %d, trojkaty %d\n", card, tee ? " (teownik)" : "", static_cast<int>( parts ), static_cast<int>( triangles ) );
        // 0416: z modeli tylko 6 uchwytów równoległych 5570 na linie nośnej (2 przy dźwigarze, 4 na końcach V)
        check( built && middleerrors == 0 && triangles > 200 && ( std::string( card ) == "0416" ? parts == 8 : parts >= 2 * 5 ),
            ( std::string( "kotwienie srodkowe " ) + card + ( std::string( card ) == "0416" ? ": liny od dzwigara, bez urzadzen na slupach" : ": urzadzenia na obu slupach (z izolatorem i ze sruba rzymska)" ) ).c_str() );
        // 0416 z modeli (Jan 2026-12-05): uchwyt 4590-01 pod dźwigarem z dwoma uchami (ucho 0,385 m wzdłuż toru), z każdego szakla 4720
        // i izolator 7150 w stronę zacisku
        if( std::string( card ) == "0416" ) {
            auto const hooked { CatenaryFittings.point };
            CatenaryFittings.point = []( std::string const &Model, std::string const &Name, glm::dvec3 &Point ) {
                static std::map<std::string, std::map<std::string, glm::dvec3>> const points {
                    { "4590-01", { { "eye_1", { 0.0, 0.0, 0.385 } }, { "eye_2", { 0.0, 0.0, -0.385 } } } },
                    { "4720-01", { { "hole_1", { 0.1, 0.0, 0.0 } } } },
                    { "7150-01", { { "hole_1", { 0.83242, 0.0, 0.0 } } } } };
                for( auto const &model : points ) {
                    if( Model.find( model.first + ".t3d" ) == std::string::npos ) { continue; }
                    auto const found { model.second.find( Name ) };
                    Point = found != model.second.end() ? found->second : glm::dvec3 { 0.0 };
                    return true;
                }
                return false;
            };
            auto const from { simulation::State.created.size() };
            catenary_chain_update( 0, *catenary_chain_get( 0 ) );
            CatenaryFittings.point = hooked;
            std::map<std::string, std::vector<glm::dvec3>> placed;
            auto gantryskin { false };
            for( auto item { from }; item < simulation::State.created.size(); ++item ) {
                auto const &made { simulation::State.created[ item ] };
                for( auto const *part : { "4590-01", "4720-01", "7150-01" } ) {
                    if( made.alive && made.entry.find( std::string( part ) + ".t3d" ) != std::string::npos ) { placed[ part ].push_back( made.position ); }
                }
                if( made.alive && made.entry.find( "4590-01.t3d bramki/test_bramka" ) != std::string::npos ) { gantryskin = true; }
            }
            auto const spread { placed[ "4720-01" ].size() == 2 ? glm::length( placed[ "4720-01" ][ 0 ] - placed[ "4720-01" ][ 1 ] ) : 0.0 };
            std::printf( "  0416 z modeli: 4590 %zu, 4720 %zu (rozstaw %.3f m), 7150 %zu\n", placed[ "4590-01" ].size(), placed[ "4720-01" ].size(), spread, placed[ "7150-01" ].size() );
            check( placed[ "4590-01" ].size() == 1 && placed[ "4720-01" ].size() == 2 && placed[ "7150-01" ].size() == 2 && std::abs( spread - 0.77 ) < 0.01,
                "kotwienie srodkowe 0416 z modeli: 4590 pod dzwigarem, z obu uch szakla 4720 i izolator 7150" );
            check( gantryskin, "kotwienie srodkowe 0416: uchwyt 4590 w teksturze bramki" );
            // kotwienie stałe na zwisie (43-0463): uchwyt 4590-02 pod dźwigarem w teksturze bramki, łańcuchy z ucha, bez 4430
            catenary::anchor beamanchor;
            beamanchor.name = "kb";
            beamanchor.device = "0403";
            beamanchor.network = "C120-2C";
            beamanchor.on = "n2";
            beamanchor.toward[ 0 ] = c.at[ 0 ]; beamanchor.toward[ 1 ] = c.at[ 1 ]; beamanchor.toward[ 2 ] = c.at[ 2 ];
            auto const createdbefore { simulation::State.created.size() };
            auto const beamindex { catenary_anchor_add( "td_srodek2_test.scm", beamanchor ) };
            auto const *beamresult { catenary_anchor_result( beamindex ) };
            auto beamclamp { false };
            auto hinge { false };
            for( auto item { createdbefore }; item < simulation::State.created.size(); ++item ) {
                auto const &made { simulation::State.created[ item ] };
                if( made.alive && made.entry.find( "4590-02.t3d bramki/test_bramka" ) != std::string::npos ) { beamclamp = true; }
                if( made.alive && made.entry.find( "4430-01.t3d" ) != std::string::npos ) { hinge = true; }
            }
            auto eye { beamresult != nullptr && beamresult->hinges.size() == 2 };
            for( auto const &at : beamresult != nullptr ? beamresult->hinges : std::vector<catenary::tensioner_hinge> {} ) { eye = eye && std::abs( at.at[ 0 ] - 0.385 ) < 1e-6 && std::abs( at.at[ 2 ] ) < 1e-6; }
            std::printf( "  0463 na zwisie: 4590-02 %d, 4430 %d, przeguby w uchu %d\n", beamclamp, hinge, eye );
            check( beamclamp && false == hinge && eye, "kotwienie stale na zwisie (0463): uchwyt 4590-02 pod dzwigarem w teksturze bramki, lancuchy z ucha" );
            catenary_anchor_remove( beamindex );
        }
        // rozbiórka (Jan 2026-11-24): lina została (zwisa i leży), ucięta, same uchwyty, nic, w budowie; zapis i odczyt
        if( std::string( card ) == "0418" ) {
            auto stripped { *catenary_chain_get( 0 ) };
            stripped.dismantled = 1;
            std::array<std::size_t, 5> wparts {};
            std::array<std::size_t, 5> wtriangles {};
            std::array<bool, 5> wbuilt {};
            for( int wreck = 0; wreck < 5; ++wreck ) {
                stripped.middle_dismantled = wreck;
                catenary_chain_update( 0, stripped );
                wbuilt[ wreck ] = catenary_chain_middle( 0, wparts[ wreck ], wtriangles[ wreck ] );
            }
            std::vector<std::string> words;
            std::istringstream stream { catenary::write_chain( stripped ) };
            for( std::string word; stream >> word; ) { words.push_back( word ); }
            catenary::suspension_file again;
            std::vector<std::string> trouble;
            catenary::parse_suspensions( words, "rozbiorka", again, trouble, false );
            auto const read { trouble.empty() && again.chains.size() == 1 && again.chains.front().middle_dismantled == 4 };
            stripped.dismantled = 0;
            stripped.middle_dismantled = -1;
            catenary_chain_update( 0, stripped );
            std::size_t backparts { 0 }, backtriangles { 0 };
            catenary_chain_middle( 0, backparts, backtriangles );
            std::printf( "  kotwienie srodkowe rozebrane: czesci/trojkaty zostala %d/%d ucieta %d/%d rozkradzione %d/%d nic %d/%d w budowie %d/%d, z powrotem %d/%d\n",
                static_cast<int>( wparts[ 0 ] ), static_cast<int>( wtriangles[ 0 ] ), static_cast<int>( wparts[ 1 ] ), static_cast<int>( wtriangles[ 1 ] ),
                static_cast<int>( wparts[ 2 ] ), static_cast<int>( wtriangles[ 2 ] ), static_cast<int>( wparts[ 3 ] ), static_cast<int>( wtriangles[ 3 ] ),
                static_cast<int>( wparts[ 4 ] ), static_cast<int>( wtriangles[ 4 ] ), static_cast<int>( backparts ), static_cast<int>( backtriangles ) );
            // cały łańcuch ma dodatkowo 6 uchwytów równoległych 5570 na linie nośnej (2 przy słupie, 4 na końcach V), rozebrany - nie
            check( read && wparts[ 0 ] + 8 == parts && wparts[ 1 ] + 8 == parts && wtriangles[ 0 ] > wtriangles[ 1 ] && wtriangles[ 1 ] > 0 && wtriangles[ 2 ] == 0
                && wparts[ 2 ] > 0 && wparts[ 2 ] < parts && wparts[ 3 ] == 0 && wtriangles[ 3 ] == 0 && wparts[ 4 ] < parts && wtriangles[ 4 ] == 0
                && backparts == parts && backtriangles == triangles,
                "kotwienie srodkowe rozebranego lancucha: lina zostala / ucieta / same uchwyty / nic / w budowie, zapis i odczyt" );
        }
    }
    std::remove( "tests/catenary/td_srodek2_test.scm" );

    // 6c. wysięgniki rozstawione na konsoli 4890-02 słupa 1611-11: para "umbrella" z punktami "spread" po 0,594 m wzdłuż toru
    {
        catenary_scene_clear(); errors.clear(); logs.clear();
        auto a { entry }, b { entry };
        a.name = "ra"; b.name = "rb"; a.umbrella = b.umbrella = "rz";
        a.has_spread = b.has_spread = true;
        a.at[ 2 ] = a.rope[ 2 ] = 100.247 + 0.594; b.at[ 2 ] = b.rope[ 2 ] = 100.247 - 0.594;
        a.spread[ 0 ] = b.spread[ 0 ] = -2.313; a.spread[ 1 ] = b.spread[ 1 ] = 0.2;
        a.spread[ 2 ] = 100.247 + 0.594; b.spread[ 2 ] = 100.247 - 0.594;
        auto single { entry }; single.name = "rs"; single.pole[ 2 ] = single.at[ 2 ] = single.rope[ 2 ] = 300.0;
        auto const alone { catenary_scene_add( "td_rozstaw.scm", single ) };
        auto const first { catenary_scene_add( "td_rozstaw.scm", a ) };
        auto const second { catenary_scene_add( "td_rozstaw.scm", b ) };
        auto const na { catenary_scene_parts( alone ) }, n1 { catenary_scene_parts( first ) }, n2 { catenary_scene_parts( second ) };
        std::printf( "  rozstawione: osobno %zu czesci, pierwszy %zu (slup, konsole), drugi %zu\n", na, n1, n2 );
        for( auto const &error : errors ) { std::printf( "    %s\n", error.c_str() ); }
        check( errors.empty() && na > 10 && n1 > n2 && n2 > 5 && n1 >= na, "wysiegniki rozstawione: para na konsoli 4890 sklada sie bez bledow (slup i konsole stawia pierwszy)" );
        catenary_scene_remove( second );
        check( errors.empty() && catenary_scene_parts( first ) == n1, "wysiegnik rozstawiony sam na konsoli: po usunieciu drugiego dalej na konsoli ze slupem" );
    }

    // 6d. sześć wysięgników na jednym słupie bez nazw par (użytkownik 2026-11-18): po każdej stronie dwa rozstawione na konsoli
    // i jeden w osi słupa; słup stawia pierwszy, konsolę po każdej stronie pierwszy rozstawiony z tej strony, parasol w osi -
    // mocowania dwustronne
    {
        catenary_scene_clear(); errors.clear(); logs.clear();
        std::vector<std::size_t> made;
        for( int side = 0; side < 2; ++side ) {
            auto const x { side == 0 ? 0.687 : -2.313 - 3.0 };
            for( int slot = 0; slot < 3; ++slot ) {
                auto one { entry };
                one.name = "g" + std::to_string( side ) + std::to_string( slot );
                one.umbrella.clear();
                one.pole[ 2 ] = 500.0;
                one.at[ 0 ] = one.rope[ 0 ] = x;
                auto const along { slot == 0 ? 0.0 : slot == 1 ? 0.594 : -0.594 };
                one.at[ 2 ] = one.rope[ 2 ] = 500.0 + along;
                if( slot > 0 ) {
                    one.has_spread = true;
                    one.spread[ 0 ] = -2.313; one.spread[ 1 ] = 0.2; one.spread[ 2 ] = 500.0 + along;
                }
                made.push_back( catenary_scene_add( "td_szesc.scm", one ) );
            }
        }
        std::size_t total { 0 }, smallest { 1000 };
        for( auto const index : made ) { total += catenary_scene_parts( index ); smallest = std::min( smallest, catenary_scene_parts( index ) ); }
        std::printf( "  szesc na slupie: czesci razem %zu, najmniej %zu, pierwszy %zu\n", total, smallest, catenary_scene_parts( made.front() ) );
        for( auto const &error : errors ) { std::printf( "    %s\n", error.c_str() ); }
        check( errors.empty() && smallest > 5 && catenary_scene_parts( made.front() ) > catenary_scene_parts( made[ 3 ] ),
            "szesc wysiegnikow na jednym slupie (2 rozstawione + 1 w osi na strone) bez nazw par: skladaja sie, slup stawia pierwszy" );
        catenary_scene_remove( made.front() );
        check( errors.empty() && catenary_scene_parts( made[ 1 ] ) > 5 && catenary_scene_parts( made[ 3 ] ) > 5, "po usunieciu pierwszego slup stawia nastepny, reszta zostaje" );
    }

    // 6b. lina nośna z innego wysięgnika (rozstawione na konsoli): w punkcie m2 przewody przez m2, lina przez h2 1,2 m dalej
    {
        auto a { entry }, b { entry }, c { entry }, h { entry };
        a.name = "m1"; b.name = "m2"; c.name = "m3"; h.name = "h2";
        b.at[ 2 ] = b.rope[ 2 ] = b.pole[ 2 ] = 160.247;
        h.at[ 2 ] = h.rope[ 2 ] = h.pole[ 2 ] = 161.447;
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 220.247;
        catenary::chain line;
        line.name = "lr"; line.power = "pwr01"; line.type = "C120-2C";
        line.messenger_from = { { "m2", "h2" } };
        line.suspensions = { "m1", "m2", "m3" };
        auto const written { catenary::write_chain( line ) };
        std::string text { catenary::write_suspension( a ) + "\n" + catenary::write_suspension( b ) + "\n" + catenary::write_suspension( c ) + "\n"
            + catenary::write_suspension( h ) + "\n" + written + "\n" };
        { std::ofstream out { "tests/catenary/td_lina_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear(); mock_deleted_spans = 0;
        cParser directive( "td_lina_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        // przęsło 1 kończy przewód w m2 (160.247), linę w h2 (161.447); przęsło 2 odwrotnie
        auto ropes { 0 }, wires { 0 };
        for( auto const &body : mock_span_bodies ) {
            if( body.find( "161.447" ) != std::string::npos ) { ++ropes; }
            if( body.find( "160.247" ) != std::string::npos ) { ++wires; }
        }
        for( auto const &error : errors ) { std::printf( "    %s\n", error.c_str() ); }
        check( written.find( " messenger_from m2 h2 suspensions" ) != std::string::npos && mock_span_bodies.size() == 2 && ropes == 2 && wires == 2 && errors.empty(),
            "lina nosna z innego wysiegnika (messenger_from): oba przesla przy m2 z lina przez h2, przewodem przez m2" );
    }

    // 6b''. uchwyt liny wyżej (above_pole): wysięgnik samej liny 129x 0,60 m nad liną, mocowania ponad najwyższym położeniem słupa
    {
        catenary_scene_clear(); errors.clear(); logs.clear();
        catenary_scene_resolve();
        auto high { entry };
        high.name = "uh"; high.card = 1290; high.execution = 1; high.above_pole = true;
        high.rope[ 1 ] += 0.60;
        auto const text { catenary::write_suspension( high ) };
        std::vector<std::string> tokens; std::istringstream words { text }; for( std::string w; words >> w; ) { tokens.push_back( w ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "zapis", parsed, problems );
        auto const added { catenary_scene_add( "td_wyzej_test.scm", high ) };
        auto lowered { false };
        for( auto const &line : logs ) { if( line.find( "lowered" ) != std::string::npos ) { lowered = true; } }
        for( auto const &error : errors ) { std::printf( "    %s\n", error.c_str() ); }
        check( problems.empty() && text.find( " above_pole" ) != std::string::npos && parsed.entries.size() == 1 && parsed.entries.front().above_pole
            && catenary_scene_parts( added ) > 5 && false == lowered && errors.empty(),
            "uchwyt liny wyzej: zapis above_pole, wysiegnik samej liny sklada sie bez sciecia mocowan do slupa" );
        catenary_scene_clear();
    }

    // 6b'. dwa wysięgi pomocnicze z wysięgnikiem samej liny między nimi (oba messenger_from tego samego): lina w ich punktach
    // to lina trzymającego przesunięta wzdłuż łańcucha - przęsło między nimi prosto przez siodło, linki trafiają w końce lin
    {
        auto a { entry }, p { entry }, q { entry }, c { entry }, h { entry };
        a.name = "s1"; p.name = "sa"; q.name = "sb"; c.name = "s3"; h.name = "sh";
        p.at[ 2 ] = p.rope[ 2 ] = p.pole[ 2 ] = 159.462;
        q.at[ 2 ] = q.rope[ 2 ] = q.pole[ 2 ] = 161.032;
        h.at[ 2 ] = h.rope[ 2 ] = h.pole[ 2 ] = 160.247;
        h.rope[ 1 ] += 0.05;
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 220.247;
        catenary::chain line;
        line.name = "lp"; line.power = "pwr01"; line.type = "C120-2C";
        line.messenger_from = { { "sa", "sh" }, { "sb", "sh" } };
        line.suspensions = { "s1", "sa", "sb", "s3" };
        std::string text { catenary::write_suspension( a ) + "\n" + catenary::write_suspension( p ) + "\n" + catenary::write_suspension( q ) + "\n"
            + catenary::write_suspension( c ) + "\n" + catenary::write_suspension( h ) + "\n" + catenary::write_chain( line ) + "\n" };
        { std::ofstream out { "tests/catenary/td_lina2_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear(); mock_deleted_spans = 0;
        cParser directive( "td_lina2_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        char ropey[ 32 ];
        std::snprintf( ropey, sizeof( ropey ), "%.3f", h.rope[ 1 ] );
        auto through { 0 }, holderz { 0 };
        for( auto const &body : mock_span_bodies ) {
            if( body.find( std::string( ropey ) + " 159.462" ) != std::string::npos || body.find( std::string( ropey ) + " 161.032" ) != std::string::npos ) { ++through; }
            if( body.find( "160.247" ) != std::string::npos ) { ++holderz; }
        }
        for( auto const &error : errors ) { std::printf( "    %s\n", error.c_str() ); }
        check( mock_span_bodies.size() == 3 && through == 3 && holderz == 0 && errors.empty(),
            "wysiegi pomocnicze z wysiegnikiem samej liny miedzy nimi: lina w ich punktach na wysokosci siodla, przewody prosto" );
        std::remove( "tests/catenary/td_lina2_test.scm" );
    }

    // 6d. lina i przewody zakotwione osobno: lina na 0405 (k1 na słupie 184 m), przewody na 0404 (k2 na słupie 190 m)
    {
        auto a { entry }, c { entry };
        a.name = "s0001"; c.name = "s0002";
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 160.0;
        catenary::anchor rope, wires;
        rope.name = "k1"; rope.device = "0405"; rope.network = "C120-2C"; rope.pole_type = "1611-11";
        rope.pole[ 0 ] = -2.4; rope.pole[ 1 ] = 0.2; rope.pole[ 2 ] = 184.0;
        std::copy( std::begin( c.at ), std::end( c.at ), rope.toward.begin() );
        wires = rope;
        wires.name = "k2"; wires.device = "0404"; wires.pole[ 2 ] = 190.0;
        catenary::chain line;
        line.name = "l1"; line.power = "pwr01"; line.type = "C120-2C"; line.anchor_end = "k1"; line.anchor_end_contact = "k2";
        line.suspensions = { "s0001", "s0002" };
        auto const written { catenary::write_chain( line ) };
        std::string text { catenary::write_suspension( a ) + "\n" + catenary::write_suspension( c ) + "\n" + catenary::write_anchor( rope ) + "\n" + catenary::write_anchor( wires ) + "\n" + written + "\n" };
        { std::ofstream out { "tests/catenary/td_kotwa2_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear(); mock_deleted_spans = 0;
        cParser directive( "td_kotwa2_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        double wire[ 3 ] { 0.0, 0.0, 0.0 }, messenger[ 3 ] { 0.0, 0.0, 0.0 };
        auto good { mock_span_bodies.size() == 2 && catenary_anchor_size() == 2 };
        if( good ) {
            std::istringstream body { mock_span_bodies.back() };
            std::string skip;
            std::getline( body, skip );
            std::getline( body, skip );
            body >> wire[ 0 ] >> wire[ 1 ] >> wire[ 2 ];
            std::getline( body, skip );
            std::getline( body, skip );
            body >> messenger[ 0 ] >> messenger[ 1 ] >> messenger[ 2 ];
        }
        for( auto const &error : errors ) { std::printf( "    %s\n", error.c_str() ); }
        std::printf( "  osobno: przewody do %.2f, lina do %.2f\n", wire[ 2 ], messenger[ 2 ] );
        check( good && errors.empty() && written.find( " anchor_end_contact k2" ) != std::string::npos && wire[ 2 ] > 184.5 && wire[ 2 ] < 190.0 && messenger[ 2 ] < 184.0 && messenger[ 2 ] > 182.0,
            "lina na 0405 i przewody na 0404 na innym slupie: ostatnie przeslo konczy line na jednym, przewody na drugim" );
        std::remove( "tests/catenary/td_kotwa2_test.scm" );
    }

    // 6e. lina kotwiona na słupie wysięgnika samych przewodów 079x (Jan 2026-12-21, z gruntu): s0001 - s0002 (12xx) - s0003 (0791) na 184 m
    // z kotwieniem liny k1, przewody dalej do k2 na 208 m
    {
        auto a { entry }, c { entry }, d { entry };
        a.name = "s0001"; c.name = "s0002"; d.name = "s0003";
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 130.0;
        d.at[ 2 ] = d.rope[ 2 ] = d.pole[ 2 ] = 184.0;
        d.card = 793; d.execution = 1; d.has_rope = false;
        catenary::anchor rope, wires;
        rope.name = "k1"; rope.device = "0482-m"; rope.network = "C120-2C"; rope.pole_type = d.pole_type; rope.on = "s0003";
        std::copy( std::begin( d.pole ), std::end( d.pole ), std::begin( rope.pole ) );
        std::copy( std::begin( c.at ), std::end( c.at ), rope.toward.begin() );
        wires = rope;
        wires.name = "k2"; wires.device = "0482-c"; wires.on.clear(); wires.pole_type = "1611-11"; wires.pole[ 2 ] = 208.0;
        std::copy( std::begin( d.at ), std::end( d.at ), wires.toward.begin() );
        catenary::chain line;
        line.name = "l1"; line.power = "pwr01"; line.type = "C120-2C"; line.anchor_end = "k1"; line.anchor_end_contact = "k2";
        line.suspensions = { "s0001", "s0002", "s0003" };
        std::string text;
        for( auto const *item : { &a, &c, &d } ) { text += catenary::write_suspension( *item ) + "\n"; }
        text += catenary::write_anchor( rope ) + "\n" + catenary::write_anchor( wires ) + "\n" + catenary::write_chain( line ) + "\n";
        { std::ofstream out { "tests/catenary/td_kotwa3_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        cParser directive( "td_kotwa3_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        // punkty przęsła: przewód A, B, lina A, B
        auto const points = []( std::string const &Body ) {
            std::array<std::array<double, 3>, 4> found {};
            std::istringstream body { Body };
            std::string skip;
            std::getline( body, skip );
            for( auto &point : found ) { body >> point[ 0 ] >> point[ 1 ] >> point[ 2 ]; }
            return found;
        };
        for( auto const &error : errors ) { std::printf( "    %s\n", error.c_str() ); }
        auto good { errors.empty() && mock_span_bodies.size() == 3 && catenary_chain_messenger_early( 0, false ) && false == catenary_chain_messenger_early( 0, true ) };
        if( good ) {
            auto const drop { points( mock_span_bodies[ 1 ] ) }, tail { points( mock_span_bodies[ 2 ] ) };
            std::printf( "  079x: przewody %.2f -> %.2f -> %.2f, lina do %.2f na %.2f\n", drop[ 0 ][ 2 ], drop[ 1 ][ 2 ], tail[ 1 ][ 2 ], drop[ 3 ][ 2 ], drop[ 3 ][ 1 ] );
            good = std::abs( drop[ 1 ][ 2 ] - 184.0 ) < 0.01 && std::abs( tail[ 0 ][ 2 ] - 184.0 ) < 0.01 && tail[ 1 ][ 2 ] > 200.0 && tail[ 1 ][ 2 ] < 208.0
                && drop[ 3 ][ 2 ] > 178.0 && drop[ 3 ][ 2 ] < 184.0 && drop[ 3 ][ 1 ] > drop[ 1 ][ 1 ]
                && mock_span_bodies[ 0 ].find( "gap messenger" ) == std::string::npos && mock_span_bodies[ 1 ].find( "gap messenger" ) == std::string::npos
                && mock_span_bodies[ 2 ].find( "gap messenger -10" ) != std::string::npos && mock_span_bodies[ 1 ].find( " 0.000 3 " ) != std::string::npos;
        }
        check( good, "lina kotwiona na slupie 079x: lina konczy sie tam, przewody ida dalej do swojego kotwienia, ostatnie przeslo bez liny" );
        // słup 12xx przesunięty: urządzenie liny idzie za nim i przęsła przy nim od nowa
        {
            mock_span_bodies.clear();
            auto moved { c };
            moved.at[ 0 ] += 0.5; moved.rope[ 0 ] += 0.5;
            for( std::size_t k = 0; k < catenary_scene_size(); ++k ) { if( catenary_scene_get( k ) != nullptr && catenary_scene_get( k )->name == "s0002" ) { catenary_scene_update( k, moved ); break; } }
            check( mock_span_bodies.size() >= 2 && errors.empty(), "lina kotwiona na slupie 079x: przesuniety slup przed nim, przesla od nowa" );
        }
        // słup krzyżowo-kotwowy (rys. 4.9): na słupie stoi wysięgnik drugiej sieci, a 079x jest na nim drugi (shared_pole)
        {
            auto other { entry };
            other.name = "s0004";
            other.at[ 2 ] = other.rope[ 2 ] = other.pole[ 2 ] = 184.0;
            auto const added { catenary_scene_add( catenary_scene_file_of( 0 ), other ) };
            auto shared { d };
            shared.shared_pole = true;
            catenary_scene_update( 2, shared );
            check( catenary_chain_messenger_early( 0, false ) && errors.empty() && catenary_anchor_result( 0 ) != nullptr,
                "lina kotwiona na slupie krzyzowo-kotwowym: 079x obok wysiegnika drugiej siec" );
            // kotwienie wskazane na wysięgniku drugiej sieci tego słupa: to samo
            auto moved { *catenary_anchor_get( 0 ) };
            moved.on = "s0004";
            catenary_anchor_update( 0, moved );
            check( catenary_chain_messenger_early( 0, false ) && errors.empty(), "lina kotwiona na slupie krzyzowo-kotwowym: kotwienie na wysiegniku drugiej sieci" );
            moved.on = "s0003";
            catenary_anchor_update( 0, moved );
            catenary_scene_update( 2, d );
            catenary_scene_remove( added );
        }
        // kotwienie przewodów przeniesione na istniejący słup z wysięgnikiem (użytkownik 2026-12-22)
        {
            auto other { entry };
            other.name = "s0005";
            other.at[ 2 ] = other.rope[ 2 ] = other.pole[ 2 ] = 214.0;
            auto const added { catenary_scene_add( catenary_scene_file_of( 0 ), other ) };
            auto const own { *catenary_anchor_get( 1 ) };
            auto moved { own };
            moved.on = "s0005"; moved.pole_type = other.pole_type;
            std::ranges::copy( other.pole, std::begin( moved.pole ) );
            mock_span_bodies.clear();
            catenary_anchor_update( 1, moved );
            auto const tail { mock_span_bodies.empty() ? points( "" ) : points( mock_span_bodies.back() ) };
            auto furthest { 0.0 };
            for( auto const &body : mock_span_bodies ) { furthest = std::max( furthest, points( body )[ 1 ][ 2 ] ); }
            std::printf( "  przewody na istniejacym slupie: koniec na %.2f, przesel od nowa %zu\n", furthest, mock_span_bodies.size() );
            check( errors.empty() && furthest > 206.0 && furthest < 214.0 && catenary_chain_messenger_early( 0, false ) && tail[ 0 ][ 2 ] > 0.0,
                "lina kotwiona na slupie 079x: kotwienie przewodow na istniejacym slupie z wysiegnikiem" );
            catenary_anchor_update( 1, own );
            catenary_scene_remove( added );
        }
        // osobne kotwienia złożone jak pełne 0461 (Jan 2026-12-22): na obu słupach prowadnica 5070 i pierścień, przewody bez 5040
        {
            auto const ropeown { *catenary_anchor_get( 0 ) };
            auto const wiresown { *catenary_anchor_get( 1 ) };
            auto const guides = []( std::size_t const From, std::string const &Part ) {
                std::size_t count { 0 };
                for( auto k { From }; k < simulation::State.created.size(); ++k ) { count += simulation::State.created[ k ].entry.find( Part ) != std::string::npos ? 1 : 0; }
                return count;
            };
            auto matching { true };
            for( std::size_t k = 0; k < 2; ++k ) {
                auto changed { k == 0 ? ropeown : wiresown };
                changed.device = ( k == 0 ? "0461-m" : "0461-c" );
                auto const from { simulation::State.created.size() };
                catenary_anchor_update( k, changed );
                matching = matching && guides( from, "5070-02" ) >= 1 && guides( from, "5080-01" ) >= 1 && guides( from, "5040-02" ) == 0;
            }
            check( matching && errors.empty() && catenary_chain_messenger_early( 0, false ), "osobne kotwienia 0461-m / 0461-c: oba z prowadnica i pierscieniem, bez odsadzenia" );
            catenary_anchor_update( 0, ropeown );
            catenary_anchor_update( 1, wiresown );
        }
        // to samo na początku łańcucha (sieć wychodząca z przęsła sześciosłupowego, rys. 4.9): lista podwieszeń odwrócona
        {
            catenary_scene_update( 1, c );
            auto turned { *catenary_chain_get( 0 ) };
            std::ranges::reverse( turned.suspensions );
            turned.anchor_start = "k1"; turned.anchor_start_contact = "k2";
            turned.anchor_end.clear(); turned.anchor_end_contact.clear();
            mock_span_bodies.clear(); mock_span_names.clear();
            catenary_chain_update( 0, turned );
            auto mirrored { mock_span_bodies.size() == 3 && catenary_chain_messenger_early( 0, true ) && false == catenary_chain_messenger_early( 0, false ) };
            if( mirrored ) {
                auto const tail { points( mock_span_bodies[ 0 ] ) }, drop { points( mock_span_bodies[ 1 ] ) };
                std::printf( "  079x na poczatku: przewody %.2f -> %.2f -> %.2f, lina od %.2f\n", tail[ 0 ][ 2 ], tail[ 1 ][ 2 ], drop[ 1 ][ 2 ], drop[ 2 ][ 2 ] );
                mirrored = tail[ 0 ][ 2 ] > 200.0 && std::abs( tail[ 1 ][ 2 ] - 184.0 ) < 0.01 && std::abs( drop[ 1 ][ 2 ] - 130.0 ) < 0.01
                    && drop[ 2 ][ 2 ] > 178.0 && drop[ 2 ][ 2 ] < 184.0 && mock_span_bodies[ 0 ].find( "gap messenger -10" ) != std::string::npos
                    && mock_span_bodies[ 1 ].find( " 0.000 3 " ) != std::string::npos && mock_span_bodies[ 2 ].find( " 0.000 3 " ) == std::string::npos;
            }
            check( mirrored && errors.empty(), "lina kotwiona na slupie 079x na poczatku lancucha: tak samo" );
        }
        std::remove( "tests/catenary/td_kotwa3_test.scm" );
    }

    // 6. kotwienie ciężarowe na końcu łańcucha: słup i urządzenie, ostatnie przęsło bez wieszaków do uchwytów krańcowych,
    // temperatura przestawia ciężary i przęsło
    {
        auto a { entry }, c { entry };
        a.name = "s0001"; c.name = "s0002";
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 160.0;
        catenary::anchor anchor;
        anchor.name = "k1"; anchor.network = "C120-2C"; anchor.pole_type = "1611-11";
        anchor.pole[ 0 ] = -2.4; anchor.pole[ 1 ] = 0.2; anchor.pole[ 2 ] = 184.0;
        anchor.toward[ 0 ] = c.at[ 0 ]; anchor.toward[ 1 ] = c.at[ 1 ]; anchor.toward[ 2 ] = c.at[ 2 ];
        anchor.distance = 700.0; anchor.color = "szary"; anchor.top_color = "zolty";
        catenary::chain line;
        line.name = "l1"; line.power = "pwr01"; line.type = "C120-2C"; line.anchor_end = "k1";
        line.suspensions = { "s0001", "s0002" };
        std::string text { catenary::write_suspension( a ) + "\n" + catenary::write_suspension( c ) + "\n" + catenary::write_anchor( anchor ) + "\n" + catenary::write_chain( line ) + "\n" };
        { std::ofstream out { "tests/catenary/td_kotwa_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear(); mock_deleted_spans = 0;
        Global.AirTemperature = 10.f;
        auto const before { simulation::State.created.size() };
        cParser directive( "td_kotwa_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        auto const *result { catenary_anchor_result( 0 ) };
        check( catenary_anchor_size() == 1 && result != nullptr && result->warnings.empty() && catenary_anchor_parts( 0 ) > 30 && simulation::State.created.size() > before + 30,
            ( "kotwienie: slup i urzadzenie w scenerii (" + std::to_string( catenary_anchor_parts( 0 ) ) + " czesci)" ).c_str() );
        // przęsła: s0001-s0002 z wieszakami, s0002-k1 bez (odstęp 0)
        auto good { mock_span_bodies.size() == 2 };
        double end[ 3 ] { 0.0, 0.0, 0.0 };
        if( good ) {
            std::istringstream body { mock_span_bodies.back() };
            std::string skip;
            std::getline( body, skip );
            std::getline( body, skip );
            body >> end[ 0 ] >> end[ 1 ] >> end[ 2 ];
            good = mock_span_bodies.back().find( "0.400 0.000 3 0.040 vis" ) != std::string::npos && mock_span_bodies.front().find( "0.400 4.000 3 0.040 vis" ) != std::string::npos;
            std::printf( "  koniec przewodow przy kotwieniu: %.3f %.3f %.3f\n", end[ 0 ], end[ 1 ], end[ 2 ] );
        }
        // urządzenie od czoła słupa w stronę s0002: rolka 1,75 m, dźwignia, łańcuchy ~1,4 m, więc koniec ok. 3,5-4,5 m od słupa
        good = good && end[ 2 ] < 184.0 - 3.0 && end[ 2 ] > 184.0 - 5.5 && end[ 1 ] > 0.2 + 6.0 && end[ 1 ] < 0.2 + 6.8;
        check( good, "kotwienie: ostatnie przeslo bez wieszakow konczy sie na uchwytach krancowych urzadzenia" );
        // łańcuch z jednym podwieszeniem i kotwieniem (Jan 2026-12-06: przęsło naprężenia czterosłupowe - sieć B zaczyna się kotwieniem
        // i jednym słupem krzyżowym): jedno przęsło do kotwienia, zapis czytany z powrotem; bez kotwienia - za krótki
        {
            auto const saved { *catenary_chain_get( 0 ) };
            auto single { saved };
            single.suspensions = { "s0002" };
            mock_span_bodies.clear();
            catenary_chain_update( 0, single );
            auto const spans { mock_span_bodies.size() };
            std::vector<std::string> tokens;
            {
                std::istringstream words { catenary::write_chain( single ) };
                for( std::string word; words >> word; ) { tokens.push_back( word ); }
            }
            catenary::suspension_file reread;
            std::vector<std::string> problems;
            catenary::parse_suspensions( tokens, "test", reread, problems, false );
            auto const parsed { problems.empty() };
            auto bare { single };
            bare.anchor_end.clear();
            std::printf( "  lancuch z jednym podwieszeniem i kotwieniem: przesel %zu, odczyt %d, bez kotwienia za krotki %d\n", spans, parsed && reread.chains.size() == 1, bare.too_short() );
            check( spans == 1 && parsed && reread.chains.size() == 1 && bare.too_short(), "lancuch z jednym podwieszeniem i kotwieniem: jedno przeslo, zapis czytany" );
            // kotwienie - jeden wysięgnik - kotwienie (Jan 2026-12-21, Poznań Gł.): dwa przęsła; bez obu kotwień łańcuch znika
            {
                auto const *existing { catenary_anchor_get( 0 ) };
                auto second { *existing };
                second.name = "k_drugie";
                second.on.clear();
                second.pole[ 2 ] = 2.0 * second.toward[ 2 ] - second.pole[ 2 ];
                auto const other { catenary_anchor_add( catenary_anchor_file( 0 ), second ) };
                auto both { single };
                both.anchor_start = second.name;
                mock_span_bodies.clear();
                catenary_chain_update( 0, both );
                auto const spansboth { mock_span_bodies.size() };
                auto const listed { catenary_chain_members( 0 ).size() };
                catenary_chain_update( 0, bare );
                auto const gone { catenary_chain_get( 0 ) == nullptr };
                std::printf( "  kotwienie - wysiegnik - kotwienie: przesel %zu, podwieszen %zu, bez kotwien znika %d\n", spansboth, listed, gone );
                check( spansboth == 2 && listed == 1 && gone, "kotwienie - jeden wysiegnik - kotwienie: dwa przesla, bez kotwien lancuch znika" );
                catenary_anchor_remove( other );
            }
            catenary_chain_update( 0, saved );
        }
        // przeliczenie łańcucha i całej sieci (Jan 2026-12-06): te same części, ile było
        {
            auto const alive = []() { std::size_t count { 0 }; for( auto const &made : simulation::State.created ) { count += made.alive ? 1 : 0; } return count; };
            auto const before { alive() };
            catenary_chain_refresh( 0 );
            auto const chained { alive() };
            catenary_scene_refresh();
            auto const whole { alive() };
            std::printf( "  przeliczenie: czesci %zu, po lancuchu %zu, po calej sieci %zu\n", before, chained, whole );
            check( before > 0 && chained == before && whole == before, "przeliczenie lancucha i calej sieci: tyle samo czesci" );
        }
        // izolowane przęsło naprężenia na końcu z kotwieniem: 7150 + 2x 5120 (przęsło atrapy nie jest liczone wg typu - jeden na
        // przewody, jeden na linę), przerwa "gap" 2 m od słupa krzyżowego tylko w przęśle do kotwienia
        {
            auto isolated { *catenary_chain_get( 0 ) };
            // ile 7150 / 5120 robi samo przebudowanie łańcucha (urządzenie kotwienia), potem różnica z izolowanym
            auto const counted = [ & ]( catenary::chain const &Data, int &Insulators, int &Clamps ) {
                auto const from { simulation::State.created.size() };
                catenary_chain_update( 0, Data );
                Insulators = Clamps = 0;
                for( auto i { from }; i < simulation::State.created.size(); ++i ) {
                    if( simulation::State.created[ i ].entry.find( "components/7150-01.t3d" ) != std::string::npos ) { ++Insulators; }
                    if( simulation::State.created[ i ].entry.find( "components/5120-01.t3d" ) != std::string::npos ) { ++Clamps; }
                }
            };
            int baseinsulators { 0 }, baseclamps { 0 }, insulators { 0 }, clamps { 0 };
            counted( isolated, baseinsulators, baseclamps );
            isolated.isolated[ 1 ] = true;
            mock_span_bodies.clear();
            counted( isolated, insulators, clamps );
            insulators -= baseinsulators;
            clamps -= baseclamps;
            double g0 { 0.0 }, g1 { 0.0 };
            auto gapped { 0 };
            for( auto const &body : mock_span_bodies ) {
                if( auto const at { body.find( " gap contact " ) }; at != std::string::npos ) { ++gapped; std::istringstream gap { body.substr( at + 13 ) }; gap >> g0 >> g1; }
            }
            std::printf( "  izolowane przeslo naprezenia: 7150 %d, 5120 %d, przerwa %.3f-%.3f (przesel z przerwa %d)\n", insulators, clamps, g0, g1, gapped );
            check( insulators == 2 && clamps == 4 && gapped == 1 && g0 > 1.0 && g1 < 3.2 && g1 - g0 > 0.9,
                "izolowane przeslo naprezenia: izolatory 7150 z zaciskami 5120 przy slupie krzyzowym, przewody i lina z przerwa" );
            isolated.isolated[ 1 ] = false;
            catenary_chain_update( 0, isolated );
            mock_span_bodies.clear();
        }
        auto const warm { result->b };
        mock_span_bodies.clear();
        Global.AirTemperature = -20.f;
        catenary_scene_temperature();
        result = catenary_anchor_result( 0 );
        check( result->b > warm + 0.3 && mock_span_bodies.size() == 2, "mroz: rolka dalej od slupa, przesla lancucha z kotwieniem od nowa" );
        // brakujące ciężary: sieć krótsza, przęsła łańcucha z mniejszym naciągiem
        {
            auto data { *catenary_anchor_get( 0 ) };
            auto const frost { *result };
            data.missing = 4;
            mock_span_bodies.clear();
            catenary_anchor_update( 0, data );
            auto const *thin { catenary_anchor_result( 0 ) };
            auto const tension { std::count_if( mock_span_bodies.begin(), mock_span_bodies.end(), []( std::string const &Body ) { return Body.find( " tension " ) != std::string::npos; } ) };
            std::printf( "  4 brakujace ciezary: naciag %.0f -> %.0f daN, siec krotsza o %.3f m, przesel z naciagiem %d\n", frost.tension, thin->tension, thin->shortening, static_cast<int>( tension ) );
            check( thin->shortening > 0.02 && thin->b > frost.b && tension == 2, "brakujace ciezary: siec krotsza (przekroje z tablicy przewodow), przesla z mniejszym naciagiem" );
            data.missing = 0;
            mock_span_bodies.clear();
            catenary_anchor_update( 0, data );
            result = catenary_anchor_result( 0 );
            check( std::none_of( mock_span_bodies.begin(), mock_span_bodies.end(), []( std::string const &Body ) { return Body.find( " tension " ) != std::string::npos; } ),
                "pelny stos: przesla z naciagiem typu sieci" );
        }
        // kotwienie stale 0403 zamiast ciezarowego: bez ciezarow, przeslo do niego od nowa, z powrotem 0461
        {
            auto data { *catenary_anchor_get( 0 ) };
            data.device = "0403";
            mock_span_bodies.clear();
            catenary_anchor_update( 0, data );
            auto const *fixed { catenary_anchor_result( 0 ) };
            auto const devices { catenary_anchor_devices() };
            auto const listed { std::count_if( devices.begin(), devices.end(), []( catenary_anchor_card const &Item ) { return Item.card == "0403" && Item.fixed; } ) == 1
                && std::count_if( devices.begin(), devices.end(), []( catenary_anchor_card const &Item ) { return Item.card == "0471" && Item.series && false == Item.fixed; } ) == 1
                && std::none_of( devices.begin(), devices.end(), []( catenary_anchor_card const &Item ) { return Item.card.find( '-' ) != std::string::npos && Item.title.empty(); } )
                && std::count_if( devices.begin(), devices.end(), []( catenary_anchor_card const &Item ) { return Item.card == "0461-2x2" && false == Item.title.empty(); } ) == 1 };
            std::printf( "  kotwienie stale: czesci %d, uwagi %d, przesel od nowa %d\n", static_cast<int>( catenary_anchor_parts( 0 ) ), fixed != nullptr ? static_cast<int>( fixed->warnings.size() ) : -1, static_cast<int>( mock_span_bodies.size() ) );
            check( listed && fixed != nullptr && fixed->fixed && fixed->weights == 0 && catenary_anchor_parts( 0 ) > 10 && mock_span_bodies.size() == 2,
                "kotwienie stale 0403 w scenerii: lista kart, bez ciezarow, przesla od nowa" );
            data.device = "0471";
            catenary_anchor_update( 0, data );
            auto const *series { catenary_anchor_result( 0 ) };
            check( series != nullptr && false == series->fixed && series->weights > 0 && series->warnings.empty() && std::abs( series->b - 2.50 ) < 0.6,
                "rolki szeregowe 0471 w scenerii: bez uwag" );
            // rozbiórka 0471 (Jan 2026-12-05): przegub 4450 zostaje w uchwytach, rolki stałe nie wchodzą w słup, wózek wisi pionowo pod
            // małą rolką stałą; kotwienie stałe 0403: przegub prosto, łańcuch od jego końca
            auto const chainbefore { *catenary_chain_get( 0 ) };
            {
                auto stripped { chainbefore };
                stripped.dismantled = 1;
                catenary_chain_update( 0, stripped );
            }
            for( auto const wreck : { 1, 4 } ) {
                auto wrecked { data };
                wrecked.dismantled = wreck;
                catenary_anchor_update( 0, wrecked );
                auto const *hung { catenary_anchor_result( 0 ) };
                auto const find = [ hung ]( char const *Role ) -> catenary::tensioner_placement const * {
                    if( hung == nullptr ) { return nullptr; }
                    auto const found { std::ranges::find( hung->parts, std::string( Role ), &catenary::tensioner_placement::role ) };
                    return found != hung->parts.end() ? &*found : nullptr; };
                auto const *bigpulley { catenary_scene_tensioners() != nullptr ? catenary_scene_tensioners()->pulley( "4460-03" ) : nullptr };
                auto const bigradius { ( bigpulley != nullptr ? 0.5 * bigpulley->diameter : 1.0 ) + 0.03 };
                auto const *hinge { find( "mount.1" ) }, *fixedbig { find( "pulley_fixed" ) }, *fixedsmall { find( "pulley_fixed_small" ) }, *moving { find( "pulley_moving" ) };
                auto const good { hinge != nullptr && fixedbig != nullptr && fixedsmall != nullptr && moving != nullptr
                    && std::abs( std::abs( hinge->rotation[ 0 ] ) - 1.0 ) < 1e-6 && fixedbig->position[ 0 ] - bigradius > 0.029
                    && std::abs( moving->position[ 0 ] - fixedsmall->position[ 0 ] ) < 1e-6 && std::abs( moving->position[ 1 ] - fixedsmall->position[ 1 ] ) < 1e-6
                    && moving->position[ 2 ] < fixedsmall->position[ 2 ] - 1.0 };
                if( fixedbig != nullptr && fixedsmall != nullptr && moving != nullptr ) {
std::printf( "  0471 rozebrane %d: rolka stala duza x %.3f z %.3f, mala x %.3f z %.3f, wozek x %.3f z %.3f\n", wreck, fixedbig->position[ 0 ], fixedbig->position[ 2 ],
                        fixedsmall->position[ 0 ], fixedsmall->position[ 2 ], moving->position[ 0 ], moving->position[ 2 ] );
                }
                check( good, wreck == 1 ? "rozbiorka 0471 (uciete): przegub w uchwytach, rolki poza slupem, wozek pionowo pod mala rolka stala"
                                        : "rozbiorka 0471 (w budowie): przegub w uchwytach, rolki poza slupem, wozek pionowo pod mala rolka stala" );
            }
            catenary_chain_update( 0, chainbefore );
            catenary_anchor_update( 0, data );
            // rozdzielone 0482 nie ma sieci tego typu: bierze inne ciezarowe (0461), bez bledu
            data.device = "0482";
            catenary_anchor_update( 0, data );
            auto const *fallback { catenary_anchor_result( 0 ) };
            check( fallback != nullptr && fallback->weights > 0 && fallback->rope2.empty() && fallback->warnings.empty(), "rozdzielone 0482 dla sieci z jedna lina: zastepcze urzadzenie ciezarowe" );
            data.device = "0461";
            catenary_anchor_update( 0, data );
            result = catenary_anchor_result( 0 );
            // rozbiórka (Jan 2026-11-24): kotwienie łańcucha rozebranego - całe, ucięte (stos na ziemi), rozkradzione (same uchwyty
            // do słupa), nic, w budowie (bez ciężarów i łańcuchów do drutów); zapis i odczyt wpisu
            {
                auto const whole { catenary_anchor_parts( 0 ) };
                auto stripped { *catenary_chain_get( 0 ) };
                stripped.dismantled = 1;
                catenary_chain_update( 0, stripped );
                auto const count = [ &data ]( int const Wreck, int const Weights ) {
                    auto wrecked { data };
                    wrecked.dismantled = Wreck;
                    wrecked.dismantled_weights = Weights;
                    catenary_anchor_update( 0, wrecked );
                    return catenary_anchor_parts( 0 );
                };
                auto const roles = []( auto const Test ) {
                    auto const *now { catenary_anchor_result( 0 ) };
                    return now != nullptr && std::all_of( now->parts.begin(), now->parts.end(), Test );
                };
                auto const intact { count( 0, 0 ) };
                auto const intactrope { catenary_anchor_result( 0 )->rope.size() };
                auto const cut { count( 1, 0 ) };
                auto const *fallen { catenary_anchor_result( 0 ) };
                // 2026-12-03: łańcuchy od dźwigni do drutów (izolatory) wiszą pionowo, niezależnie od dźwigni
                std::size_t links { 0 }, plumb { 0 };
                if( fallen != nullptr ) {
                    for( auto const &part : fallen->parts ) {
                        if( part.role.rfind( "messenger.", 0 ) != 0 && part.role.rfind( "contact.", 0 ) != 0 ) { continue; }
                        ++links;
                        if( std::abs( part.rotation[ 6 ] ) > 0.999 ) { ++plumb; }
                    }
                }
                std::printf( "  uciete: czlonow lancuchow do drutow %zu, pionowo %zu\n", links, plumb );
                check( links > 0 && plumb == links, "rozbiorka: lancuchy z izolatorami zwisaja pionowo ze swoich zaczepow na dzwigni" );
                // stos zsunięty: najniższy ciężar na dole prowadnicy (pierścień na jej końcu), nie niżej niż grunt; urządzenie zwisa
                // z przegubu - dźwignia pod rolkami, lina i przewody kończą się nisko
                auto const low { fallen != nullptr && fallen->lowest >= data.ground && std::any_of( fallen->parts.begin(), fallen->parts.end(), [ fallen ]( catenary::tensioner_placement const &P ) {
                    return P.role == "weight.1" && std::abs( P.position[ 2 ] - fallen->lowest ) < 0.01; } ) };
                // 2026-11-28: zwisa pod kątem 80-85 stopni od poziomu i wyprostowane (dłuższe) - koniec liny do 1,5 m od słupa
                auto const hanging { fallen != nullptr && fallen->messenger_end[ 2 ] < fallen->height - 2.0 && std::abs( fallen->messenger_end[ 0 ] ) < 1.5 && std::abs( fallen->messenger_end[ 0 ] ) > 0.2 };
                std::printf( "  uciete: spod stosu %.2f (grunt %.2f), koniec liny %.2f %.2f %.2f\n", fallen != nullptr ? fallen->lowest : 0.0, data.ground,
                    fallen != nullptr ? fallen->messenger_end[ 0 ] : 0.0, fallen != nullptr ? fallen->messenger_end[ 1 ] : 0.0, fallen != nullptr ? fallen->messenger_end[ 2 ] : 0.0 );
                auto const scattered { count( 1, 1 ) };
                auto const scrapped { count( 1, 2 ) };
                auto const scrapok { catenary_anchor_result( 0 )->rope.empty() && roles( []( catenary::tensioner_placement const &P ) {
                    return P.role.find( "bracket_" ) != std::string::npos || P.role.find( "weight." ) != std::string::npos; } ) };
                std::printf( "  rozsypane, stal na zlomie: %d czesci\n", static_cast<int>( scrapped ) );
                auto const looted { count( 2, 0 ) };
                auto const onlybrackets { roles( []( catenary::tensioner_placement const &P ) { return P.role.find( "bracket_" ) != std::string::npos; } ) };
                auto const lootedrope { catenary_anchor_result( 0 )->rope.empty() };
                auto const gone { count( 3, 0 ) };
                auto const building { count( 4, 0 ) };
                auto const noweights { roles( []( catenary::tensioner_placement const &P ) { return P.role.find( "weight." ) == std::string::npos && P.role.find( "_clamp" ) == std::string::npos; } ) };
                auto wrecked { data };
                wrecked.dismantled = 1;
                wrecked.dismantled_weights = 1;
                wrecked.dismantled_lift = -0.12;
                auto const written { catenary::write_anchor( wrecked ) };
                catenary::suspension_file again;
                std::vector<std::string> trouble;
                std::vector<std::string> words;
                std::istringstream stream { written };
                for( std::string word; stream >> word; ) { words.push_back( word ); }
                catenary::parse_suspensions( words, "rozbiorka", again, trouble, false );
                auto const read { trouble.empty() && again.anchors.size() == 1 && again.anchors.front().dismantled == 1 && again.anchors.front().dismantled_weights == 1 && std::abs( again.anchors.front().dismantled_lift + 0.12 ) < 1e-6 };
                // wg łańcucha (bez wpisu): rozkradziony - same uchwyty
                stripped.dismantled = 2;
                catenary_chain_update( 0, stripped );
                auto const bychain { count( -1, 0 ) };
                stripped.dismantled = 0;
                catenary_chain_update( 0, stripped );
                auto const back { count( -1, 0 ) };
                std::printf( "  rozbiorka kotwienia: cale %d (%d) uciete %d rozsypane %d rozkradzione %d nic %d w budowie %d, wg lancucha %d, z powrotem %d; %s\n",
                    static_cast<int>( intact ), static_cast<int>( whole ), static_cast<int>( cut ), static_cast<int>( scattered ), static_cast<int>( looted ), static_cast<int>( gone ),
                    static_cast<int>( building ), static_cast<int>( bychain ), static_cast<int>( back ), written.substr( written.find( " dismantled" ) ).c_str() );
                // ucha liny i przekładka nie powstają na rozebranej sieci (Jan 2026-11-25)
                check( intact < whole && intact + 4 >= whole && intactrope > 0 && cut == intact && low && hanging && scattered == intact && scrapok && scrapped < scattered && looted > 1 && looted < whole / 3 && onlybrackets && lootedrope
                    && gone <= 2 && building > looted && building < whole && noweights && read && bychain == looted && back == whole,
                    "rozbiorka: kotwienie cale / uciete / rozsypane / rozkradzione / nic / w budowie, zapis i odczyt, wg lancucha" );
                data.dismantled = -1;
                catenary_anchor_update( 0, data );
                result = catenary_anchor_result( 0 );
            }
        }
        // obrys urządzenia dla edytora: czoło słupa w stronę s0002 na wysokości rolek, rolka ruchoma dalej, kolumna ciężarów pionowo;
        // kotwienie kończy łańcuch l1 (koniec)
        {
            double shape[ 4 ][ 3 ];
            bool start { true };
            auto const has { catenary_anchor_shape( 0, shape ) };
            auto const chain { catenary_anchor_chain( 0, start ) };
            auto const height { result->height + 0.2 };
            auto good { has && chain == 0 && false == start };
            good = good && std::abs( shape[ 0 ][ 1 ] - height ) < 1e-6 && shape[ 0 ][ 2 ] < 184.0 && shape[ 0 ][ 2 ] > 183.5;
            good = good && std::abs( ( shape[ 0 ][ 2 ] - shape[ 1 ][ 2 ] ) - result->b ) < 0.05;
            good = good && std::abs( shape[ 2 ][ 0 ] - shape[ 3 ][ 0 ] ) < 1e-9 && std::abs( shape[ 2 ][ 2 ] - shape[ 3 ][ 2 ] ) < 1e-9 && std::abs( shape[ 3 ][ 1 ] - ( result->s + 0.2 ) ) < 1e-6;
            std::printf( "  obrys kotwienia: czolo %.2f %.2f %.2f, rolka ruchoma %.2f %.2f %.2f, ciezary %.2f..%.2f\n", shape[ 0 ][ 0 ], shape[ 0 ][ 1 ], shape[ 0 ][ 2 ], shape[ 1 ][ 0 ], shape[ 1 ][ 1 ], shape[ 1 ][ 2 ], shape[ 3 ][ 1 ], shape[ 2 ][ 1 ] );
            check( good, "kotwienie: obrys dla edytora (czolo slupa, rolka ruchoma, kolumna ciezarow) i lancuch, ktory konczy" );
        }
        // kotwienie na istniejącym słupie (podwieszenie s0003 za s0002): bez własnego słupa, za słupem idzie po przesunięciu
        {
            auto pole3 { entry };
            pole3.name = "s0003"; pole3.at[ 2 ] = pole3.rope[ 2 ] = pole3.pole[ 2 ] = 184.0;
            auto const carrier { catenary_scene_add( "td_kotwa_test.scm", pole3 ) };
            catenary::anchor on { anchor };
            on.name = "k2"; on.on = "s0003";
            auto const partsown { catenary_anchor_parts( 0 ) };
            Global.AirTemperature = 10.f;
            catenary_scene_temperature();
            auto const index { catenary_anchor_add( "td_kotwa_test.scm", on ) };
            auto const partson { catenary_anchor_parts( index ) };
            auto moved { *catenary_scene_get( carrier ) };
            moved.pole[ 2 ] = moved.at[ 2 ] = moved.rope[ 2 ] = 186.0;
            auto const before { mock_deleted_parts };
            catenary_scene_update( carrier, moved );
            auto const written { catenary::write_anchor( *catenary_anchor_get( index ) ) };
            check( partson > 0 && partson + 2 == partsown && mock_deleted_parts >= before + static_cast<int>( partson ) && written.find( " on s0003 " ) != std::string::npos,
                ( "kotwienie na istniejacym slupie: bez slupa i fundamentu (" + std::to_string( partson ) + " czesci), idzie za slupem, zapis z \"on\"" ).c_str() );
            // przechylony słup (lean 3° w stronę toru): urządzenie z nim, czoło na wysokości rolek o h sin 3° w stronę drutów
            double flat[ 4 ][ 3 ], leaning[ 4 ][ 3 ];
            catenary_anchor_shape( index, flat );
            auto tilted { *catenary_scene_get( carrier ) };
            tilted.lean = 3.0;
            catenary_scene_update( carrier, tilted );
            catenary_anchor_shape( index, leaning );
            auto const h { flat[ 0 ][ 1 ] - tilted.pole[ 1 ] };
            auto const expected { h * std::sin( 3.0 * 3.14159265358979323846 / 180.0 ) };
            std::printf( "  kotwienie na przechylonym slupie: czolo x %.3f -> %.3f (oczekiwane +%.3f), y %.3f -> %.3f\n", flat[ 0 ][ 0 ], leaning[ 0 ][ 0 ], expected, flat[ 0 ][ 1 ], leaning[ 0 ][ 1 ] );
            check( std::abs( ( leaning[ 0 ][ 0 ] - flat[ 0 ][ 0 ] ) - expected ) < 0.02 && leaning[ 0 ][ 1 ] < flat[ 0 ][ 1 ], "kotwienie na istniejacym slupie idzie za jego przechylem" );
        }
        // przeniesienie ciągu do innego pliku: łańcuch l1 z s0001, s0002 i kotwieniem k1 (s0003 z k2 nie należy do ciągu);
        // w pliku docelowym jest już s0001, więc przeniesione dostaje nową nazwę i łańcuch ją podaje
        {
            auto other { entry };
            other.name = "s0001"; other.at[ 2 ] = other.rope[ 2 ] = other.pole[ 2 ] = 300.0;
            catenary_scene_add( "td_inny_test.scm", other );
            std::size_t first { catenary_scene_size() };
            for( std::size_t k = 0; k < catenary_scene_size(); ++k ) {
                if( catenary_scene_file_of( k ) == "td_kotwa_test.scm" && catenary_scene_get( k ) != nullptr && catenary_scene_get( k )->name == "s0001" ) { first = k; }
            }
            auto const plan { catenary_scene_move( first, "td_inny_test.scm", false ) };
            mock_span_bodies.clear();
            auto const done { catenary_scene_move( first, "td_inny_test.scm", true ) };
            auto const *chain { catenary_chain_get( 0 ) };
            auto good { plan.suspensions == 2 && plan.chains == 1 && plan.anchors == 1 && plan.renamed == 1 && done.total() == plan.total() && chain != nullptr };
            good = good && catenary_chain_file( 0 ) == "td_inny_test.scm" && chain->suspensions == std::vector<std::string>{ "s0001_2", "s0002" } && chain->anchor_end == "k1";
            good = good && catenary_anchor_file( 0 ) == "td_inny_test.scm" && catenary_anchor_file( 1 ) == "td_kotwa_test.scm" && mock_span_bodies.size() == 2;
            std::printf( "  przeniesienie: podwieszen %d, lancuchow %d, kotwien %d, nowych nazw %d, przesel od nowa %d\n", static_cast<int>( done.suspensions ), static_cast<int>( done.chains ),
                static_cast<int>( done.anchors ), static_cast<int>( done.renamed ), static_cast<int>( mock_span_bodies.size() ) );
            check( good, "przeniesienie ciagu do innego pliku: lancuch, jego podwieszenia i kotwienie, nazwy zajete w pliku docelowym zmienione" );
            check( catenary_scene_move( first, "td_inny_test.scm", true ).total() == 0, "przeniesienie do tego samego pliku: nic" );
        }
        Global.AirTemperature = 15.f;
        std::remove( "tests/catenary/td_kotwa_test.scm" );
    }
    // odciąg sieci (0312-1) w połowie rozpiętości 72 m: lina nośna w jego miejscu wg całej rozpiętości (niżej niż przy podwieszeniach),
    // przęsła po obu stronach z dopiskiem "pull" (wieszaki i linka Y wg 72 m), odciąg złożony na słupie (lina, izolator, ramiona, uchwyt)
    {
        catenary_scene_clear(); catenary_scene_resolve(); errors.clear(); mock_span_bodies.clear();
        auto a { entry }, b { entry }, c { entry };
        a.name = "s0001"; b.name = "s0002"; c.name = "s0003";
        for( auto *d : { &a, &b, &c } ) { d->has_rope = true; d->rope[ 0 ] = d->at[ 0 ]; d->rope[ 1 ] = 5.8 + 1.7; }
        a.at[ 2 ] = a.rope[ 2 ] = a.pole[ 2 ] = 0.0;
        b.at[ 2 ] = b.rope[ 2 ] = b.pole[ 2 ] = 36.0;
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 72.0;
        b.card = 312; b.execution = 1;
        auto const ia { catenary_scene_add( "td_odciag_test.scm", a ) };
        auto const ib { catenary_scene_add( "td_odciag_test.scm", b ) };
        catenary_scene_add( "td_odciag_test.scm", c );
        catenary::cantilever_result pulled;
        auto const probed { catenary_scene_probe( b, pulled ) };
        catenary::chain line;
        line.name = "o1"; line.power = "pwr01"; line.type = "YwsC120-2C";
        line.suspensions = { "s0001", "s0002", "s0003" };
        mock_span_bodies.clear();
        auto const createdfrom { simulation::State.created.size() };
        catenary_chain_add( "td_odciag_test.scm", line );
        // lina odciągowa 9811-3 (Cu 35) w łańcuchu: bryła proceduralna przęsła, nie model linki 4490-00
        {
            int cords { 0 }, holders { 0 }, thimbles { 0 }, clips { 0 }, crimps { 0 };
            for( auto i { createdfrom }; i < simulation::State.created.size(); ++i ) {
                auto const &made { simulation::State.created[ i ].entry };
                if( made.find( "4490-00.t3d" ) != std::string::npos ) { ++cords; }
                if( made.find( "components/4270-" ) != std::string::npos ) { ++holders; }
                if( made.find( "components/6301-" ) != std::string::npos ) { ++thimbles; }
                if( made.find( "components/5270-03" ) != std::string::npos ) { ++clips; }
                if( made.find( "components/6311-" ) != std::string::npos ) { ++crimps; }
            }
            // 0312-1 (karty 43-0312, 43-0361): kausza 6301-3 przy izolatorze i 2 x 5270-3, na linie nosnej owiniecie i 2 x 5270-3; w 4270 lina
            // przechodzi bez zakonczenia, zadnej zlaczki 6311
            std::printf( "  odciag w lancuchu: modeli linki 4490-00 %d, uchwytow 4270 %d, kausz %d, zlaczek 5270-3 %d, 6311 %d\n", cords, holders, thimbles, clips, crimps );
            check( cords == 0 && holders > 0 && thimbles == 1 && clips == 4 && crimps == 0,
                "odciag w lancuchu: lina 9811-3 proceduralna (bez modelu linki), kausza i 2 x 5270-3 przy slupie, owiniecie i 2 x 5270-3 na linie nosnej" );
        }
        auto const *pull { catenary_scene_get( ib ) }, *real { catenary_scene_get( ia ) };
        auto const sag { real->rope[ 1 ] - pull->rope[ 1 ] };
        auto pulls { 0 };
        for( auto const &body : mock_span_bodies ) { if( body.find( " pull 0.000 72.000" ) != std::string::npos || body.find( " pull 36.000 72.000" ) != std::string::npos ) { ++pulls; } }
        auto const *rope { pulled.find( "rope" ) }, *insulator { pulled.find( "rope_insulator" ) }, *arms { pulled.find( "arms" ) }, *mount { pulled.find( "steady_mount" ) };
        std::printf( "  odciag 0312-1: czesci %d, lina nosna %.3f m nizej niz przy podwieszeniu, przesel z \"pull\" %d, zaczep %.3f m pod przewodem\n",
            static_cast<int>( pulled.parts.size() ), sag, pulls, pulled.values.count( "pulloff.drop" ) ? pulled.values.at( "pulloff.drop" ) : -1.0 );
        for( auto const &warning : pulled.warnings ) { std::printf( "    %s\n", warning.c_str() ); }
        check( probed && rope != nullptr && insulator != nullptr && arms != nullptr && mount != nullptr && pulled.find( "strut_mount" ) == nullptr && sag > 0.2 && pull->rope[ 1 ] - pull->at[ 1 ] > 0.1 && pulls == 2,
            "odciag sieci 0312: lina, izolator, ramiona, uchwyt 4630 na slupie; lina nosna wg calej rozpietosci, przesla z \"pull\"" );
        // karty 43-0311 ... 0326 i 35-4270 (Jan 2026-12-05): ucho 4270 (32,8 mm pod lina) w punkcie zawieszenia ramion, jedna lina od slupa
        // do osi 4270, dalej od niej do liny nosnej; wszystkie odciagi z obu wykonan
        {
            auto const *catalog { catenary_scene_catalog() };
            int tried { 0 }, eyes { 0 }, through { 0 };
            for( auto const card : { 311, 312, 313, 314, 315, 316, 321, 322, 323, 324, 325, 326 } ) {
                for( auto const execution : { 1, 2 } ) {
                    auto one { b };
                    one.card = card; one.execution = execution;
                    catenary::cantilever_result r;
                    if( false == catenary_scene_probe( one, r ) ) { continue; }
                    auto const *holder { r.find( "rope_holder" ) }, *set { r.find( "arms" ) }, *line { r.find( "rope" ) }, *tail { r.find( "rope_end" ) };
                    if( holder == nullptr || set == nullptr || line == nullptr || tail == nullptr ) { continue; }
                    ++tried;
                    auto const *setpart { catalog->part( set->part ) };
                    auto const &hold { setpart->points.at( "holder" ) };
                    double eye[ 3 ], hang[ 3 ];
                    for( int row = 0; row < 3; ++row ) {
                        eye[ row ] = holder->position[ row ] + holder->rotation[ row * 3 + 2 ] * -0.03277;
                        hang[ row ] = set->position[ row ] + set->rotation[ row * 3 + 1 ] * hold.first + set->rotation[ row * 3 + 2 ] * hold.second;
                    }
                    if( std::hypot( eye[ 1 ] - hang[ 1 ], eye[ 2 ] - hang[ 2 ] ) < 0.005 ) { ++eyes; }
                    // koniec liny (os Z linki) w osi 4270, lina nosna od niej
                    double end[ 3 ];
                    for( int row = 0; row < 3; ++row ) { end[ row ] = line->position[ row ] + line->rotation[ row * 3 + 2 ] * line->scale[ 2 ]; }
                    if( std::hypot( end[ 1 ] - holder->position[ 1 ], end[ 2 ] - holder->position[ 2 ] ) < 0.005
                     && std::hypot( tail->position[ 1 ] - holder->position[ 1 ], tail->position[ 2 ] - holder->position[ 2 ] ) < 0.005 ) { ++through; }
                }
            }
            std::printf( "  odciagi 0311-0326: zlozonych %d, ucho 4270 w zawieszeniu ramion %d, lina przez os 4270 %d\n", tried, eyes, through );
            check( tried >= 20 && eyes == tried && through == tried, "odciagi sieci: ucho 4270 trafia w ramiona, jedna lina przez uchwyt do liny nosnej (karty 0311-0326, 4270)" );
        }
        // odciąg wielotorowy: drugi tor 4,5 m dalej od słupa, odciąg bez słupa z "pull_from s0002" - lina od liny nośnej odciągu
        // pierwszego toru (izolator międzytorowy na jej początku); podwójny - dolna od uchwytu ramion, górna od liny nośnej
        for( auto const card : { 312, 322 } ) {
            auto first { *catenary_scene_get( ib ) };
            first.card = ( card == 312 ? 316 : 326 );
            catenary_scene_update( ib, first );
            auto next { first };
            next.name = "s0102"; next.card = card; next.has_pole = false; next.pole_type.clear();
            next.at[ 0 ] = first.at[ 0 ] + 4.5; next.rope[ 0 ] = next.at[ 0 ];
            next.has_attach = true; std::copy( std::begin( first.rope ), std::end( first.rope ), next.attach );
            next.pull_from = "s0002";
            auto const in { catenary_scene_add( "td_odciag_test.scm", next ) };
            auto const parts { catenary_scene_parts( in ) };
            auto const *placed { catenary_scene_get( in ) };
            auto const written { catenary::write_suspension( *placed ) };
            // początek liny: pojedynczy na linie nośnej s0002, podwójny niżej (uchwyt ramion s0002)
            auto const start { placed->attach[ 1 ] - catenary_scene_get( ib )->rope[ 1 ] };
            std::printf( "  odciag wielotorowy %d: czesci %d, poczatek liny %.3f m wzgledem liny nosnej poprzedniego\n", card, static_cast<int>( parts ), start );
            check( parts == ( card == 312 ? 5u : 8u ) && written.find( " pull_from s0002" ) != std::string::npos && ( card == 312 ? std::abs( start ) < 1e-6 : start < -0.1 ),
                ( "odciag wielotorowy " + std::to_string( card ) + ": bez slupa, lina od odciagu sasiedniego toru, zapis \"pull_from\"" ).c_str() );
            // zacisk 5640 z modelu (Jan 2026-12-05): na linie nośnej odciągu pośredniego, lina dalszego z jego otworu (3,5 cm nad liną)
            if( card == 312 ) {
                auto const hooked { CatenaryFittings.point };
                CatenaryFittings.point = []( std::string const &Model, std::string const &Name, glm::dvec3 &Point ) {
                    if( Model.find( "5640-01.t3d" ) == std::string::npos ) { return false; }
                    Point = Name == "wire_1" ? glm::dvec3 { 0.0, 0.035, 0.0 } : glm::dvec3 { 0.0 };
                    return true;
                };
                auto const from { simulation::State.created.size() };
                catenary_scene_update( in, *catenary_scene_get( in ) );
                catenary_scene_update( ib, *catenary_scene_get( ib ) );
                std::size_t clamps { 0 };
                for( auto item { from }; item < simulation::State.created.size(); ++item ) {
                    if( simulation::State.created[ item ].alive && simulation::State.created[ item ].entry.find( "5640-01.t3d" ) != std::string::npos ) { ++clamps; }
                }
                auto const raised { catenary_scene_get( in )->attach[ 1 ] - catenary_scene_get( ib )->rope[ 1 ] };
                CatenaryFittings.point = hooked;
                std::printf( "  odciag posredni: zaciskow 5640 %zu, poczatek liny dalszego %.3f m nad lina nosna\n", clamps, raised );
                check( clamps == 1 && std::abs( raised - 0.035 ) < 1e-6, "odciag posredni: zacisk 5640 na linie nosnej, lina dalszego z jego otworu" );
            }
            catenary_scene_remove( in );
        }
        std::remove( "tests/catenary/td_odciag_test.scm" );
    }
    // odciągi nóg bramki (Jan 2026-12-03): obejma 1550 na nodze, niesie je pierwsze podwieszenie łańcucha na tej bramce; bez wpisu nic
    {
        catenary::gantry gate;
        gate.name = "b1"; gate.beam = "E100"; gate.side = -1; gate.high = true;
        gate.masts[ 0 ] = "3031-1"; gate.masts[ 1 ] = "3032-1";
        gate.points[ 0 ][ 0 ] = 0.0; gate.points[ 0 ][ 1 ] = 0.2; gate.points[ 0 ][ 2 ] = 50.0;
        gate.points[ 1 ][ 0 ] = 9.992; gate.points[ 1 ][ 1 ] = 0.2; gate.points[ 1 ][ 2 ] = 50.0;
        catenary::pole_guy out;
        out.heading = 180.0;    // od bramki w -X
        gate.guys[ 0 ].push_back( out );
        catenary::suspension drop;
        drop.name = "d1"; drop.card = 1112; drop.execution = 1; drop.range_max = 1000;
        drop.has_at = true; drop.at[ 0 ] = 4.0; drop.at[ 1 ] = 5.8; drop.at[ 2 ] = 50.1;
        drop.has_rope = true; drop.rope[ 0 ] = 4.0; drop.rope[ 1 ] = 7.5; drop.rope[ 2 ] = 50.1;
        drop.has_pole = true; drop.pole_type = "4850-3"; drop.pole[ 0 ] = 2.0; drop.pole[ 1 ] = 0.2 + 7.75; drop.pole[ 2 ] = 50.1;
        auto next { entry };
        next.name = "d2";
        next.at[ 2 ] = next.rope[ 2 ] = next.pole[ 2 ] = 110.0;
        catenary::chain line;
        line.name = "lb"; line.power = "pwr01"; line.type = "C120-2C";
        line.suspensions = { "d1", "d2" };
        std::string text { catenary::write_gantry( gate ) + "\n" + catenary::write_suspension( drop ) + "\n" + catenary::write_suspension( next ) + "\n" + catenary::write_chain( line ) + "\n" };
        { std::ofstream file { "tests/catenary/td_odciag_bramki_test.scm", std::ios::binary }; file << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        cParser directive( "td_odciag_bramki_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        std::size_t carrier { catenary_scene_size() };
        for( std::size_t k = 0; k < catenary_scene_size(); ++k ) { if( auto const *s { catenary_scene_get( k ) }; s != nullptr && s->name == "d1" ) { carrier = k; } }
        auto const ends { catenary_guy_ends( false, carrier ) };
        auto good { ends.size() == 2 };
        if( good ) {
            auto const &top { ends[ 0 ] }, &head { ends[ 1 ] };
            auto const reach { std::hypot( head.x - top.x, head.z - top.z ) };
            std::printf( "  odciag nogi bramki: glowica %.3f m od ucha (chce 8,100), na %.3f (chce 0,200), zaczep %.3f nad glowica (chce 7,100), ucho x %.3f (lico nogi po -X)\n",
                reach, head.y, top.y - head.y, top.x );
            good = std::abs( reach - 8.1 ) < 1e-6 && std::abs( head.y - 0.2 ) < 1e-6 && std::abs( top.y - head.y - 7.1 ) < 1e-6 && top.x < -0.05 && top.x > -0.6
                && std::abs( head.z - 50.0 ) < 1e-6;
        }
        // bez odciągów: podwieszenie nic nie niesie; zapis bramki bez "guy"
        auto bare { *catenary_gantry_get( 0 ) };
        bare.guys[ 0 ].clear();
        catenary_gantry_update( 0, bare );
        auto const cleared { catenary_guy_ends( false, carrier ).empty() && catenary::write_gantry( bare ).find( " guy" ) == std::string::npos };
        // i z powrotem na drugiej nodze
        bare.guys[ 1 ].push_back( out );
        catenary_gantry_update( 0, bare );
        auto const again { catenary_guy_ends( false, carrier ).size() == 2 && catenary_guy_ends( false, carrier )[ 0 ].x > 9.992 - 0.6 };
        check( good && cleared && again, "odciagi nog bramki: obejma 7,10 m nad glowica, rysuje je podwieszenie na bramce, zmiana bramki je przestawia" );
        std::remove( "tests/catenary/td_odciag_bramki_test.scm" );
    }
    // szablony przęseł naprężenia (traction_overlaps.txt) i znacznik izolowanego końca łańcucha
    {
        auto const &cards { catenary_scene_overlaps() };
        catenary::overlap_card const *four { nullptr }, *six { nullptr };
        for( auto const &card : cards ) {
            if( card.name == "33-0060-3" ) { four = &card; }
            if( card.name == "13-0060-30" ) { six = &card; }
        }
        auto good { cards.size() == 19 && four != nullptr && six != nullptr };
        good = good && std::abs( four->offset( 0 ) + 22.0 ) < 1e-9 && std::abs( four->offset( 3 ) - 54.0 ) < 1e-9 && std::abs( four->length() - 76.0 ) < 1e-9 && four->fits( 3 ) && false == four->fits( 4 );
        good = good && six->poles[ six->first_crossing() ].name == "K1" && std::abs( six->length() - 183.0 ) < 1e-9 && std::abs( six->anchor_rope - 7.0 ) < 1e-9;
        catenary::chain line;
        line.name = "li"; line.power = "p1"; line.isolated[ 1 ] = true; line.suspensions = { "a", "b" };
        auto const written { catenary::write_chain( line ) };
        catenary::suspension a { entry }, b { entry };
        a.name = "a"; b.name = "b"; b.at[ 2 ] = b.rope[ 2 ] = b.pole[ 2 ] += 60.0;
        std::istringstream words { catenary::write_suspension( a ) + " " + catenary::write_suspension( b ) + " " + written };
        std::vector<std::string> tokens; for( std::string word; words >> word; ) { tokens.push_back( word ); }
        catenary::suspension_file parsed; std::vector<std::string> problems;
        catenary::parse_suspensions( tokens, "element", parsed, problems );
        good = good && written.find( " isolated end" ) != std::string::npos && problems.empty() && parsed.chains.size() == 1 && parsed.chains[ 0 ].isolated[ 1 ] && false == parsed.chains[ 0 ].isolated[ 0 ];
        check( good, "szablony przesel naprezenia: 19 kart, 0060-3 K1 w zerze, kotwowe -22 / +54 m; lancuch \"isolated end\" zapis i odczyt" );
    }
    // dyrektywa "catenary" w bloku origin: punkty pliku względem niego, zapis z edytora z powrotem względny
    {
        catenary_scene_clear(); errors.clear();
        { std::ofstream out { "tests/catenary/td_origin_test.scm", std::ios::binary };
          out << "node 1000 0 o1 suspension scheme 1124 1 at 0.687 5.800 0.247 rope 0.687 7.500 0.247 pole 1611-11 -2.313 0.200 0.247 endsuspension\n"; }
        double const offset[ 3 ] { 1000.0, 10.0, -500.0 };
        cParser directive( "td_origin_test.scm endcatenary" );
        catenary_scene_load( directive, offset );
        catenary_scene_resolve();
        auto const *loaded { catenary_scene_get( 0 ) };
        auto good { loaded != nullptr && std::abs( loaded->at[ 0 ] - 1000.687 ) < 1e-6 && std::abs( loaded->at[ 1 ] - 15.8 ) < 1e-6 && std::abs( loaded->pole[ 2 ] + 499.753 ) < 1e-6 };
        if( good ) {
            auto moved { *loaded };
            moved.at[ 0 ] += 0.1; moved.rope[ 0 ] += 0.1;
            catenary_scene_update( 0, moved );
            std::string message;
            catenary_scene_save( message );
            std::ifstream in { "tests/catenary/td_origin_test.scm", std::ios::binary };
            std::string text { std::istreambuf_iterator<char>( in ), std::istreambuf_iterator<char>() };
            good = text.find( "at 0.787 5.800 0.247" ) != std::string::npos && text.find( "pole 1611-11 -2.313 0.200 0.247" ) != std::string::npos;
            if( false == good ) { std::printf( "  %s\n", text.c_str() ); }
        }
        check( good, "origin: dyrektywa catenary w bloku origin przesuwa punkty, zapis z edytora wzgledny" );
        std::remove( "tests/catenary/td_origin_test.scm" );
    }
    // zapis wpisów w pliku warstwy i wczytanie z powrotem (ścieżka scenerii: catenary_scene_node przed FirstInit, potem
    // catenary_scene_loaded i resolve) - łańcuch z kotwieniem musi dać te same przęsła co przed zapisem
    {
        catenary_scene_clear(); catenary_scene_resolve(); errors.clear(); mock_span_bodies.clear();
        std::string const layer { "td_warstwa.scm" };
        catenary_scene_file_inline( layer, true );
        auto a { entry }, b { entry }, c { entry };
        a.name = "s0001"; b.name = "s0002"; c.name = "s0003";
        a.at[ 2 ] = a.rope[ 2 ] = a.pole[ 2 ] = 0.0;
        b.at[ 2 ] = b.rope[ 2 ] = b.pole[ 2 ] = 60.0;
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 120.0;
        for( auto *d : { &a, &b, &c } ) { catenary_scene_add( layer, *d ); }
        catenary::chain line;
        line.name = "td_warstwa_l1"; line.power = "pwr01"; line.type = "YwsC120-2C";
        line.suspensions = { "s0001", "s0002", "s0003" };
        mock_span_bodies.clear();
        catenary_chain_add( layer, line );
        auto const before { mock_span_bodies.size() };
        auto const lines { catenary_scene_entries( layer ) };
        // jak sceneria: "node <max> <min> <nazwa> <typ>" czyta serializer, resztę do end<typ> - catenary_scene_node
        catenary_scene_clear(); errors.clear(); mock_span_bodies.clear();
        for( auto const &text : lines ) {
            std::istringstream words { text };
            std::string node, max, min, name, type;
            words >> node >> max >> min >> name >> type;
            std::string rest { std::istreambuf_iterator<char>( words ), std::istreambuf_iterator<char>() };
            cParser input( rest );
            catenary_scene_node( input, type, std::stod( max ), std::stod( min ), name, layer );
        }
        catenary_scene_loaded();
        catenary_scene_resolve();
        auto const after { mock_span_bodies.size() };
        std::printf( "  zapis w warstwie i wczytanie: wpisow %zu, przesel przed %zu, po %zu, lancuchow %zu\n", lines.size(), before, after, catenary_chain_size() );
        for( auto const &text : lines ) { std::printf( "    %s\n", text.substr( 0, 110 ).c_str() ); }
        check( before == 2 && after == before && catenary_chain_size() == 1, "wpisy sieci w pliku warstwy: po zapisie i wczytaniu te same przesla" );
    }
    for( auto const &line : errors ) { std::printf( "  %s\n", line.c_str() ); }
    // odciągi słupów do ziemi i słup niżej (Jan 2026-12-01): obejma 1550 (słup bez punktów "guy") 7,10 m nad głowicą, głowica
    // w odległości z wpisu na wysokości główki szyny + pole_lift; słup opuszczony o pole_lift; odciąg własnego słupa kotwowego
    {
        auto a { entry }, c { entry };
        a.name = "s0001"; c.name = "s0002";
        c.at[ 2 ] = c.rope[ 2 ] = c.pole[ 2 ] = 160.0;
        a.pole_lift = -0.5;
        catenary::pole_guy away;
        away.heading = 180.0;   // od toru (tor w +X od słupa)
        a.guys.push_back( away );
        catenary::anchor anchor;
        anchor.name = "k1"; anchor.network = "C120-2C"; anchor.pole_type = "1611-11";
        anchor.pole[ 0 ] = -2.4; anchor.pole[ 1 ] = 0.2; anchor.pole[ 2 ] = 184.0;
        anchor.toward[ 0 ] = c.at[ 0 ]; anchor.toward[ 1 ] = c.at[ 1 ]; anchor.toward[ 2 ] = c.at[ 2 ];
        anchor.distance = 700.0;
        // w przedłużeniu kotwienia: od punktu "toward" przez słup dalej
        auto const outx { anchor.pole[ 0 ] - anchor.toward[ 0 ] }, outz { anchor.pole[ 2 ] - anchor.toward[ 2 ] };
        catenary::pole_guy extension;
        extension.heading = std::atan2( outz, outx ) * 180.0 / 3.14159265358979323846;
        anchor.guys.push_back( extension );
        catenary::chain line;
        line.name = "l1"; line.power = "pwr01"; line.type = "C120-2C"; line.anchor_end = "k1";
        line.suspensions = { "s0001", "s0002" };
        std::string text { catenary::write_suspension( a ) + "\n" + catenary::write_suspension( c ) + "\n" + catenary::write_anchor( anchor ) + "\n" + catenary::write_chain( line ) + "\n" };
        { std::ofstream out { "tests/catenary/td_odciag_test.scm", std::ios::binary }; out << text; }
        catenary_scene_clear(); errors.clear(); logs.clear(); mock_span_bodies.clear(); mock_span_names.clear();
        Global.AirTemperature = 10.f;
        auto const before { simulation::State.created.size() };
        cParser directive( "td_odciag_test.scm endcatenary" );
        catenary_scene_load( directive );
        catenary_scene_resolve();
        std::size_t first { catenary_scene_size() };
        for( std::size_t k = 0; k < catenary_scene_size(); ++k ) { if( auto const *s { catenary_scene_get( k ) }; s != nullptr && s->name == "s0001" ) { first = k; } }
        auto const ends { catenary_guy_ends( false, first ) };
        auto good { ends.size() == 2 };
        if( good ) {
            auto const &top { ends[ 0 ] }, &head { ends[ 1 ] };
            auto const reach { std::hypot( head.x - top.x, head.z - top.z ) };
            auto const face { std::hypot( top.x - a.pole[ 0 ], top.z - a.pole[ 2 ] ) };
            std::printf( "  odciag: glowica %.3f m od ucha na slupie na %.3f (chce 8,100 na -0,300), zaczep %.3f nad glowica (chce 7,100), %.3f od osi, %s toru\n",
                reach, head.y, top.y - head.y, face, head.x < a.pole[ 0 ] ? "od" : "do" );
            good = std::abs( reach - 8.1 ) < 1e-6 && std::abs( head.y - ( 0.2 - 0.5 ) ) < 1e-6 && std::abs( top.y - head.y - 7.1 ) < 1e-6
                && face > 0.05 && face < 0.5 && head.x < a.pole[ 0 ] && std::abs( head.z - a.pole[ 2 ] ) < 1e-6;
        }
        auto lowered { false };
        for( auto i { before }; i < simulation::State.created.size(); ++i ) {
            auto const &made { simulation::State.created[ i ] };
            if( made.entry.find( "slupy/1611-11.t3d" ) != std::string::npos && std::abs( made.position.z - a.pole[ 2 ] ) < 1e-3 ) {
                lowered = std::abs( made.position.y - ( a.pole[ 1 ] - 0.5 ) ) < 1e-6;
            }
        }
        auto const anchorends { catenary_guy_ends( true, 0 ) };
        auto onanchor { anchorends.size() == 2 };
        if( onanchor ) {
            auto const &head { anchorends[ 1 ] };
            auto const along { ( head.x - anchor.pole[ 0 ] ) * outx + ( head.z - anchor.pole[ 2 ] ) * outz };
            auto const &top { anchorends[ 0 ] };
            onanchor = std::abs( std::hypot( head.x - top.x, head.z - top.z ) - 8.1 ) < 1e-6 && along > 0.0;
        }
        for( auto const &l : logs ) { if( l.find( "guy" ) != std::string::npos ) { std::printf( "    %s\n", l.c_str() ); } }
        check( good && lowered && onanchor, "odciagi: obejma 7,10 m nad glowica, glowica w odleglosci z wpisu od ucha, slup opuszczony o pole_lift, odciag kotwienia w przedluzeniu" );
        std::remove( "tests/catenary/td_odciag_test.scm" );
    }

    // fundament wylewany niżej niż słup (Jan 2026-12-21, "foundation_lift"): sam fundament, słup zostaje; palowy się nie rusza
    {
        auto const heights = [ &entry ]( std::string const &Type, std::string const &Model, double const Lift ) {
            catenary_scene_clear();
            auto data { entry };
            data.pole_type = Type;
            data.foundation_lift = Lift;
            auto const from { simulation::State.created.size() };
            catenary_scene_add( "fund.scm", data );
            std::pair<double, double> found { -100.0, -100.0 };
            for( auto k { from }; k < simulation::State.created.size(); ++k ) {
                auto const &made { simulation::State.created[ k ] };
                // słup z fazami LOD widoczny do 2000 m, choć wpis ma domyślne 1000 (gfx.catenary.far_supports)
                if( made.entry.find( "slupy/" + Type ) != std::string::npos && made.entry.find( "node 2000.0 " ) == 0 ) { found.first = made.position.y; }
                if( made.entry.find( Model ) != std::string::npos ) { found.second = made.position.y; }
            }
            return found;
        };
        // zasięg słupa: bez przełącznika jak dotąd, z nim 2000 m tylko model z fazami (1611-11 ich nie ma)
        auto const reaches = [ &entry ]( std::string const &Type ) {
            catenary_scene_clear();
            auto data { entry };
            data.pole_type = Type;
            auto const from { simulation::State.created.size() };
            catenary_scene_add( "fund.scm", data );
            return std::any_of( simulation::State.created.begin() + static_cast<std::ptrdiff_t>( from ), simulation::State.created.end(), [ & ]( auto const &Made ) { return Made.entry.find( "node 2000.0 " ) == 0; } );
        };
        auto const off { reaches( "1701-01" ) };
        Global.gfx_catenary_far_supports = true;
        check( false == off && reaches( "1701-01" ) && false == reaches( "1611-11" ), "zasieg slupow 2000 m tylko z przelacznikiem i tylko dla modeli z fazami LOD" );
        auto const plain { heights( "1701-01", "slupy/1311-01", 0.0 ) }, lowered { heights( "1701-01", "slupy/1311-01", -0.3 ) };
        std::printf( "  fundament: slup %.3f, fundament %.3f; nizej o 0,3: slup %.3f, fundament %.3f\n", plain.first, plain.second, lowered.first, lowered.second );
        check( plain.second > -50.0 && plain.first > -50.0 && lowered.first == plain.first && std::abs( lowered.second - ( plain.second - 0.3 ) ) < 1e-9,
            "foundation_lift: fundament wylewany 0,3 m nizej, slup na miejscu" );
        Global.gfx_catenary_far_supports = false;
        catenary_scene_clear();
    }

    // słup przestrzenny 1901 bez dźwigara jak zwykły słup (Jan 2026-12-01): wysięgnik składa się na nim
    {
        catenary_scene_clear(); errors.clear();
        auto probe { entry };
        probe.pole_type = "1901-01";
        probe.pole[ 0 ] = probe.at[ 0 ] - 3.2;
        catenary::cantilever_result result;
        auto const assembled { catenary_scene_probe( probe, result ) };
        for( auto const &warning : result.warnings ) { std::printf( "  uwaga (1901-01): %s\n", warning.c_str() ); }
        auto standing { false };
        for( auto const &part : result.parts ) { if( part.role == "pole" && part.part == "1901-01" ) { standing = true; } }
        check( assembled && standing, "slup 1901-01 (bez dzwigara) jak zwykly slup: wysiegnik sie sklada, slup stoi" );
    }
    // półbramka new 1901 (Jan 2026-12-01): słup new_1901-01 i dźwigar 1910-1 zerem w pivocie mount_1 (0,160 od osi, 7,783 nad główką szyny)
    {
        catenary_scene_clear(); errors.clear();
        catenary::gantry semi;
        semi.name = "pn1"; semi.beam = "1910-1"; semi.masts[ 0 ] = "new_1901-01";
        semi.points[ 0 ][ 0 ] = 0.0; semi.points[ 0 ][ 1 ] = 0.2; semi.points[ 0 ][ 2 ] = 40.0;
        semi.points[ 1 ][ 0 ] = 6.5; semi.points[ 1 ][ 1 ] = 0.2; semi.points[ 1 ][ 2 ] = 40.0;
        auto const before { simulation::State.created.size() };
        auto const index { catenary_gantry_add( "td_pn_test.scm", semi ) };
        auto pole { false }, beam { false };
        for( auto i { before }; i < simulation::State.created.size(); ++i ) {
            auto const &made { simulation::State.created[ i ] };
            if( made.entry.find( "slupy/new_1901-01.t3d" ) != std::string::npos ) { pole = std::abs( made.position.x ) < 1e-6 && std::abs( made.position.y - 0.2 ) < 1e-6; }
            if( made.entry.find( "dzwigary/1910-01.t3d" ) != std::string::npos ) {
                std::printf( "  dzwigar 1910-01 @ %.3f %.3f %.3f (chce 0,160 7,983 40)\n", made.position.x, made.position.y, made.position.z );
                beam = std::abs( made.position.x - 0.160 ) < 1e-6 && std::abs( made.position.y - ( 0.2 + 7.783 ) ) < 1e-6 && std::abs( made.position.z - 40.0 ) < 1e-6;
            }
        }
        for( auto const &e : errors ) { std::printf( "  blad: %s\n", e.c_str() ); }
        check( catenary_gantry_parts( index ) == 2 && pole && beam && errors.empty(), "polbramka new 1901: slup i dzwigar 1910 zerem w pivocie mount_1 slupa" );
        catenary_gantry_remove( index );
        semi.name = "p1905"; semi.beam = "1910-2"; semi.masts[ 0 ] = "1905-01";
        auto const second { simulation::State.created.size() };
        auto const other { catenary_gantry_add( "td_pn_test.scm", semi ) };
        auto high { false };
        for( auto i { second }; i < simulation::State.created.size(); ++i ) {
            auto const &made { simulation::State.created[ i ] };
            if( made.entry.find( "dzwigary/1910-02.t3d" ) != std::string::npos ) { high = std::abs( made.position.y - ( 0.2 + 8.635 ) ) < 1e-6 && std::abs( made.position.x - 0.160 ) < 1e-6; }
        }
        check( catenary_gantry_parts( other ) == 2 && high && errors.empty(), "polbramka 1905: dzwigar 1910-2 w pivocie na 8,635" );
        catenary_gantry_remove( other );
        // ESN-540 (Jan 2026-12-01 22:13): słup z dźwigarem w jednym modelu, zwis ESN-544 na spodzie dźwigara
        semi.name = "pe1"; semi.beam = "polbramka_esn540_11_8m"; semi.masts[ 0 ] = "polbramka_esn540_11_8m";
        auto const esn { catenary_gantry_add( "td_pn_test.scm", semi ) };
        auto const *beam540 { catenary_scene_catalog() != nullptr ? catenary_scene_catalog()->beam( "polbramka_esn540_11_8m" ) : nullptr };
        check( catenary_gantry_parts( esn ) == 1 && errors.empty() && beam540 != nullptr && catenary::cantilever_catalog::drop_fits( *beam540, "ESN-544" ),
            "polbramka ESN-540: jeden model, zwisy ESN-544 pasuja" );
        catenary_gantry_remove( esn );
        // ESN-541 + ESN-542 (Jan 2026-12-01 22:47): pivot słupa po -X, dźwigar w modelu wzdłuż -X - oba obrócone o 180°, dźwigar zerem
        // 0,316 od osi w stronę toru na 7,513, obrócony o 180° względem dźwigara 1910 tak samo skierowanej półbramki
        auto const yaw = []( std::string const &Entry ) {
            auto const at { Entry.find( " angles " ) };
            double a { 0.0 }, b { 0.0 }, c { 0.0 };
            if( at != std::string::npos ) { std::istringstream in { Entry.substr( at + 8 ) }; in >> a >> b >> c; }
            return b;
        };
        double plainyaw { 0.0 };
        {
            semi.name = "pyaw"; semi.beam = "1910-1"; semi.masts[ 0 ] = "new_1901-01";
            auto const first { simulation::State.created.size() };
            auto const plain { catenary_gantry_add( "td_pn_test.scm", semi ) };
            for( auto i { first }; i < simulation::State.created.size(); ++i ) {
                if( simulation::State.created[ i ].entry.find( "dzwigary/1910-01.t3d" ) != std::string::npos ) { plainyaw = yaw( simulation::State.created[ i ].entry ); }
            }
            catenary_gantry_remove( plain );
        }
        semi.name = "p541"; semi.beam = "ESN542-02"; semi.masts[ 0 ] = "ESN541-02-01";
        auto const third { simulation::State.created.size() };
        auto const e541 { catenary_gantry_add( "td_pn_test.scm", semi ) };
        auto placed541 { false };
        for( auto i { third }; i < simulation::State.created.size(); ++i ) {
            auto const &made { simulation::State.created[ i ] };
            if( made.entry.find( "dzwigary/ESN542-02.t3d" ) != std::string::npos ) {
                auto const turned { std::fmod( std::abs( yaw( made.entry ) - plainyaw ), 360.0 ) };
                std::printf( "  ESN542-02 @ %.3f %.3f %.3f, obrot wzgledem 1910 %.1f (chce 0,316 7,713 40, 180)\n", made.position.x, made.position.y, made.position.z, turned );
                placed541 = std::abs( made.position.x - 0.316 ) < 1e-6 && std::abs( made.position.y - ( 0.2 + 7.513 ) ) < 1e-6 && std::abs( turned - 180.0 ) < 0.01;
            }
        }
        check( catenary_gantry_parts( e541 ) == 2 && placed541 && errors.empty(), "polbramka ESN-541: dzwigar ESN-542 zerem w pivocie slupa, oba obrocone o 180" );
        catenary_gantry_remove( e541 );
    }

    std::printf( failures == 0 ? "wszystko OK\n" : "BLEDY: %d\n", failures );
    return failures;
}
