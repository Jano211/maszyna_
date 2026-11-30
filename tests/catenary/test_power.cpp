#include <array>
// Test obwodu prądu stałego nowej sieci (world/catenary_power.h): przypadki policzone ręcznie.
// Budowanie: g++ -std=c++17 -O2 -I. tests/catenary/test_power.cpp world/catenary_power.cpp -o tests/catenary/tp

#include "world/catenary_power.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>

using namespace catenary_power;

namespace {

int Failures { 0 };

void check( bool const Good, std::string const &What, double const Value = 0.0, double const Expected = 0.0 ) {
    std::printf( "%s %s: %.3f (oczekiwane %.3f)\n", Good ? "OK  " : "BLAD", What.c_str(), Value, Expected );
    if( false == Good ) { ++Failures; }
}

void near( double const Value, double const Expected, double const Tolerance, std::string const &What ) {
    check( std::abs( Value - Expected ) <= Tolerance, What, Value, Expected );
}

// łańcuch Count gałęzi o oporze R; zwraca węzeł początkowy, numery gałęzi w Branches
int chain( circuit &Circuit, int const Count, double const R, std::vector<int> &Branches, int First = -1 ) {
    auto const start { First >= 0 ? First : Circuit.add_node() };
    auto previous { start };
    for( int index = 0; index < Count; ++index ) {
        auto const node { Circuit.add_node() };
        Branches.push_back( Circuit.add_branch( previous, node, R ) );
        previous = node;
    }
    return start;
}

source supply( std::string const &Name, int const Node, double const Voltage = 3300.0, double const Internal = 0.2 ) {
    source result;
    result.name = Name;
    result.node = Node;
    result.voltage = Voltage;
    result.internal = Internal;
    return result;
}

// tor prosty wzdłuż X od X0, Count przęseł po 50 m; nazwy zasilaczy wg Names(indeks); przęsła łączone końcami
void track( std::vector<span_input> &Spans, int const Count, double const X0, double const Y, std::string ( *Names )( int ) ) {
    auto const first { static_cast<int>( Spans.size() ) };
    for( int index = 0; index < Count; ++index ) {
        span_input span;
        span.power = Names( index );
        span.ends[ 0 ][ 0 ] = X0 + index * 50.0;
        span.ends[ 1 ][ 0 ] = X0 + ( index + 1 ) * 50.0;
        span.ends[ 0 ][ 1 ] = span.ends[ 1 ][ 1 ] = Y;
        span.resistivity = 0.058e-3;
        if( index > 0 ) { span.next[ 0 ] = first + index - 1; span.nextend[ 0 ] = 1; }
        if( index + 1 < Count ) { span.next[ 1 ] = first + index + 1; span.nextend[ 1 ] = 0; }
        Spans.push_back( span );
    }
}

source_input feeder( std::string const &Name, double const X, double const Y, bool const Section = false ) {
    source_input result;
    result.parameters.name = Name;
    result.parameters.voltage = 3300.0;
    result.parameters.internal = 0.2;
    result.location[ 0 ] = X;
    result.location[ 1 ] = Y;
    result.section = Section;
    return result;
}

double feeder_current( mapping const &Map, std::string const &Name ) {
    for( std::size_t index = 0; index < Map.sources.size(); ++index ) {
        if( Map.sources[ index ] == Name ) { return Map.network.sources()[ index ].current; }
    }
    return -1.0e9;
}

} // namespace

int main() {
    // przęsło 50 m sieci YC120-2C (ok. 0,058 Ω/km) z torem (0,015 Ω/km)
    double const R { 50.0 * ( 0.058 + 0.015 ) / 1000.0 };

    // 1. jedna podstacja, pociąg 1000 A na ostatnim przęśle (100 przęseł = 5 km)
    {
        circuit c;
        std::vector<int> spans;
        auto const start { chain( c, 100, R, spans ) };
        c.add_source( supply( "A", start ) );
        c.add_load( spans.back(), 1000.0 );
        c.solve( 0.02 );
        near( c.branch_voltage( spans.back() ), 3300.0 - 1000.0 * ( 0.2 + 99.5 * R ), 0.05, "jedna podstacja, pociag na koncu 5 km" );
        near( c.sources()[ 0 ].current, 1000.0, 0.05, "prad podstacji = prad pociagu" );
    }
    // 2. dwie podstacje na końcach (zasilanie dwustronne), pociąg w środku: po połowie prądu z każdej
    double drop_two { 0.0 };
    {
        circuit c;
        std::vector<int> spans;
        auto const start { chain( c, 200, R, spans ) };
        c.add_source( supply( "A", start ) );
        c.add_source( supply( "B", c.branches().back().b ) );
        // pociąg w samym środku: na granicy przęseł 99 i 100, po połowie poboru z każdego
        c.add_load( spans[ 99 ], 500.0 );
        c.add_load( spans[ 100 ], 500.0 );
        c.solve( 0.02 );
        near( c.sources()[ 0 ].current, 500.0, 0.05, "dwustronnie: podstacja A polowa" );
        near( c.sources()[ 1 ].current, 500.0, 0.05, "dwustronnie: podstacja B polowa" );
        near( c.voltage( c.branches()[ spans[ 99 ] ].b ), 3300.0 - 500.0 * 0.2 - ( 99.0 * 500.0 + 250.0 ) * R, 0.05, "dwustronnie: napiecie w srodku" );
        drop_two = 3300.0 - c.voltage( c.branches()[ spans[ 99 ] ].b );
    }
    // 3. kabina sekcyjna: dwa tory między tymi samymi podstacjami, szyna zbiorcza w połowie łączy sieci obu torów.
    // Głowacki s. 209: przy jednym pociągu w połowie odcinka spadek napięcia mniejszy o ok. 50 %
    {
        circuit c;
        std::vector<int> one, two;
        auto const start1 { chain( c, 200, R, one ) };
        auto const start2 { chain( c, 200, R, two ) };
        // podstacja: jedna szyna zbiorcza, zasilacze na oba tory (opór kabla pomijalny wobec wewnętrznego)
        auto const busa { c.add_node() }, busb { c.add_node() };
        c.add_branch( busa, start1, 0.005 );
        c.add_branch( busa, start2, 0.005 );
        c.add_branch( busb, c.branches()[ one.back() ].b, 0.005 );
        c.add_branch( busb, c.branches()[ two.back() ].b, 0.005 );
        c.add_source( supply( "A", busa ) );
        c.add_source( supply( "B", busb ) );
        // kabina (bez źródła) w połowie: węzeł 100 obu torów
        auto const cabin { c.add_node() };
        c.add_branch( cabin, c.branches()[ one[ 99 ] ].b, 0.002 );
        c.add_branch( cabin, c.branches()[ two[ 99 ] ].b, 0.002 );
        c.add_load( one[ 99 ], 500.0 );
        c.add_load( one[ 100 ], 500.0 );
        c.solve( 0.02 );
        auto const drop { 3300.0 - c.voltage( c.branches()[ one[ 99 ] ].b ) };
        // spadek w samej sieci (bez oporu wewnętrznego podstacji, który jest taki sam w obu układach)
        auto const line_two { drop_two - 500.0 * 0.2 }, line_cabin { drop - 500.0 * 0.2 };
        check( line_cabin < line_two * 0.6 && line_cabin > line_two * 0.4, "kabina: spadek w sieci ok. polowa (Glowacki s. 209)", line_cabin, line_two * 0.5 );
    }
    // 4. dioda: podstacje o różnym napięciu bez obciążenia - słabsza nie przyjmuje prądu z mocniejszej
    {
        circuit c;
        std::vector<int> spans;
        auto const start { chain( c, 50, R, spans ) };
        c.add_source( supply( "A", start, 3300.0 ) );
        c.add_source( supply( "B", c.branches().back().b, 3400.0 ) );
        c.solve( 0.02 );
        check( false == c.sources()[ 0 ].conducting, "dioda: slabsza podstacja nie przewodzi" );
        near( c.sources()[ 1 ].current, 0.0, 0.01, "dioda: brak pradu wyrownawczego" );
        near( c.voltage( start ), 3400.0, 0.1, "dioda: napiecie sieci = mocniejsza podstacja" );
    }
    // 5. rekuperacja bez odbiorcy: podstacja bez rekuperacji, pojazd oddaje 1000 A - napięcie nie ucieka ponad próg
    {
        circuit c;
        std::vector<int> spans;
        auto const start { chain( c, 50, R, spans ) };
        c.add_source( supply( "A", start ) );
        c.add_load( spans.back(), -1000.0 );
        c.solve( 0.02 );
        auto const v { c.branch_voltage( spans.back() ) };
        check( v <= current_settings().regen_limit + 1.0 && v >= 3300.0, "rekuperacja bez odbiorcy: napiecie ograniczone", v, current_settings().regen_limit );
        near( c.sources()[ 0 ].current, 0.0, 0.01, "rekuperacja bez odbiorcy: prostownik nie przyjmuje" );
    }
    // 6. rekuperacja z odbiorcą: drugi pociąg pobiera 1000 A, pierwszy oddaje 600 A - podstacja daje resztę
    {
        circuit c;
        std::vector<int> spans;
        auto const start { chain( c, 100, R, spans ) };
        c.add_source( supply( "A", start ) );
        c.add_load( spans[ 40 ], -600.0 );
        c.add_load( spans[ 60 ], 1000.0 );
        c.solve( 0.02 );
        near( c.sources()[ 0 ].current, 400.0, 0.5, "rekuperacja z odbiorca: podstacja daje reszte" );
    }
    // 7. podstacja przyjmująca rekuperację (falownik): oddaje się w nią prąd wsteczny
    {
        circuit c;
        std::vector<int> spans;
        auto const start { chain( c, 50, R, spans ) };
        auto item { supply( "A", start ) };
        item.recuperation = true;
        c.add_source( item );
        c.add_load( spans.back(), -500.0 );
        c.solve( 0.02 );
        near( c.sources()[ 0 ].current, -500.0, 0.5, "falownik: przyjmuje 500 A" );
    }
    // 8. wyłącznik szybki: nastawa 2000 A, pociąg 3000 A - wyłącza, po czasie załącza, po 3 próbach długa przerwa
    {
        circuit c;
        std::vector<int> spans;
        auto const start { chain( c, 20, R, spans ) };
        auto item { supply( "A", start ) };
        item.trip_current = 2000.0;
        item.fast_timeout = 1.0;
        item.repetition = 3;
        item.slow_timeout = 60.0;
        c.add_source( item );
        int trips { 0 };
        bool locked { false };
        for( int step = 0; step < 300; ++step ) {
            c.clear_loads();
            c.add_load( spans.back(), 3000.0 );
            auto const was { c.sources()[ 0 ].tripped };
            c.solve( 0.1 );
            if( false == was && c.sources()[ 0 ].tripped ) { ++trips; }
            locked = locked || c.sources()[ 0 ].locked;
        }
        check( trips == 4 && locked, "wylacznik: 1 + 3 proby, potem dluga przerwa", trips, 4 );
        c.clear_loads();
        c.add_load( spans.back(), 3000.0 );
        c.solve( 0.1 );
        near( c.branch_voltage( spans.back() ), 0.0, 0.001, "wylacznik otwarty: brak napiecia" );
    }
    // 9. wyspa bez zasilacza (np. za otwartym odłącznikiem): zero woltów, bez względu na pobór
    {
        circuit c;
        std::vector<int> fed, dead;
        auto const start { chain( c, 10, R, fed ) };
        chain( c, 10, R, dead );
        c.add_source( supply( "A", start ) );
        c.add_load( dead[ 5 ], 800.0 );
        c.solve( 0.02 );
        near( c.branch_voltage( dead[ 5 ] ), 0.0, 0.001, "wyspa bez zasilacza: 0 V" );
        near( c.voltage( start ), 3300.0, 0.01, "druga wyspa nietknieta" );
    }
    // 10. wydajność: 20 000 przęseł (1000 km toru), pociągi co 5 km
    {
        circuit c;
        std::vector<int> spans;
        auto const start { chain( c, 20000, R, spans ) };
        for( int index = 0; index <= 20000; index += 300 ) {
            c.add_source( supply( "P" + std::to_string( index ), index == 0 ? start : c.branches()[ spans[ index - 1 ] ].b ) );
        }
        for( int index = 50; index < 20000; index += 100 ) { c.add_load( spans[ index ], 800.0 ); }
        c.solve( 0.02 );
        auto const begin { std::chrono::steady_clock::now() };
        int const repeats { 20 };
        for( int step = 0; step < repeats; ++step ) {
            // pociągi się ruszają: pobór trochę inny co krok
            c.clear_loads();
            for( int index = 50 + step; index < 20000; index += 100 ) { c.add_load( spans[ index ], 800.0 + step ); }
            c.solve( 0.02 );
        }
        auto const ms { std::chrono::duration<double, std::milli>( std::chrono::steady_clock::now() - begin ).count() / repeats };
        check( ms < 5.0, "wydajnosc: 20 000 przesel, ms na krok", ms, 5.0 );
    }

    // --- budowa obwodu z przęseł (etap B) ---
    // 11. izolator sekcyjny: przęsła 0-19 zasilacz A, 20-39 zasilacz B - przerwa między nimi
    {
        std::vector<span_input> spans;
        track( spans, 40, 0.0, 0.0, []( int Index ) { return std::string( Index < 20 ? "A" : "B" ); } );
        mapping map;
        build( spans, { feeder( "A", 0.0, 10.0 ), feeder( "B", 2000.0, 10.0 ) }, map );
        map.network.add_load( map.branch[ 21 ], 800.0 );
        map.network.solve( 0.02 );
        near( feeder_current( map, "A" ), 0.0, 0.01, "izolator sekcyjny: A nie zasila za izolatorem" );
        near( feeder_current( map, "B" ), 800.0, 0.01, "izolator sekcyjny: B zasila swoje" );
        check( map.network.island( map.network.branches()[ map.branch[ 19 ] ].b ) != map.network.island( map.network.branches()[ map.branch[ 20 ] ].a ), "izolator sekcyjny: dwie wyspy" );
    }
    // 11a. izolator w środku przęsła 19 (przerwa 0,45-0,55): granica elektryczna w przerwie, nie na końcu przęsła (użytkownik
    // 2026-11-21: „napięcie zniknęło dopiero od następnego przęsła”). Tylko zasilacz A: za przerwą 0 V już w przęśle 19
    {
        std::vector<span_input> spans;
        track( spans, 40, 0.0, 0.0, []( int Index ) { return std::string( Index < 20 ? "A" : "B" ); } );
        spans[ 19 ].gap[ 0 ] = 0.45;
        spans[ 19 ].gap[ 1 ] = 0.55;
        mapping map;
        build( spans, { feeder( "A", 0.0, 10.0 ) }, map );
        int branch { -1 };
        double position { 0.0 };
        auto const before { map.locate( 19, 0.3, branch, position ) };
        map.network.solve( 0.02 );
        auto const vbefore { before ? map.network.branch_voltage_at( branch, position, 0.0 ) : -1.0 };
        auto const after { map.locate( 19, 0.7, branch, position ) };
        check( before && vbefore > 3000.0 && false == after, "izolator w przesle: przed przerwa napiecie, za nia przeslo poza zasilaniem", vbefore, 3300.0 );
        // z zasilaczem B: część za przerwą z B
        mapping both;
        build( spans, { feeder( "A", 0.0, 10.0 ), feeder( "B", 2000.0, 10.0 ) }, both );
        auto const located { both.locate( 19, 0.7, branch, position ) };
        both.network.add_load( branch, 500.0, position );
        both.network.solve( 0.02 );
        near( located ? feeder_current( both, "B" ) : -1.0, 500.0, 0.01, "izolator w przesle: za przerwa zasila B" );
        near( feeder_current( both, "A" ), 0.0, 0.01, "izolator w przesle: A nie zasila za przerwa" );
    }
    // 11b. odłącznik przy izolatorze w stacji (użytkownik 2026-11-21): ten sam zasilacz po obu stronach, sekcja za izolatorem
    // zasilana tylko przez odłącznik - zamknięty: jest napięcie, otwarty: 0 V, uszyniony: zwarcie, wyłącznik zasilacza wybija
    for( int state = 0; state < 3; ++state ) {
        std::vector<span_input> spans;
        track( spans, 40, 0.0, 0.0, []( int ) { return std::string( "A" ); } );
        spans[ 19 ].gap[ 0 ] = 0.45;
        spans[ 19 ].gap[ 1 ] = 0.55;
        link_input link;
        link.name = "od19";
        link.a = 19; link.a_end = 0;
        link.b = 19; link.b_end = 1;
        link.state = state;
        auto supply { feeder( "A", 0.0, 10.0 ) };
        supply.parameters.trip_current = 3000.0;
        mapping map;
        build( spans, { supply }, map, {}, { link } );
        int branch { -1 };
        double position { 0.0 };
        auto const located { map.locate( 30, 0.5, branch, position ) };
        if( located ) { map.network.add_load( branch, 400.0, position ); }
        map.network.solve( 0.02 );
        auto const voltage { located ? map.network.branch_voltage_at( branch, position, 400.0 ) : 0.0 };
        if( state == 0 ) {
            check( voltage > 3000.0, "odlacznik zamkniety: sekcja za izolatorem zasilana przez niego", voltage, 3200.0 );
            near( map.network.branch_current( branch ) * 0.0 + feeder_current( map, "A" ), 400.0, 0.05, "odlacznik zamkniety: prad z zasilacza A" );
        }
        else if( state == 1 ) {
            check( voltage == 0.0, "odlacznik otwarty: sekcja za izolatorem bez napiecia, choc ten sam zasilacz", voltage, 0.0 );
        }
        else {
            check( voltage < 1.0, "odlacznik uszyniony: sekcja za izolatorem zwarta", voltage, 0.0 );
            auto tripped { false };
            for( std::size_t index = 0; index < map.sources.size(); ++index ) {
                if( map.sources[ index ] == "A" ) { tripped = map.network.sources()[ index ].tripped; }
            }
            check( false == tripped, "odlacznik uszyniony: sekcja przed nim nietknieta (strona B zwarta, odlacznik otwarty)" );
        }
    }
    // uszyniony od strony zasilania (zwarcie na sekcji pod napięciem): wyłącznik zasilacza wybija
    {
        std::vector<span_input> spans;
        track( spans, 40, 0.0, 0.0, []( int ) { return std::string( "A" ); } );
        spans[ 19 ].gap[ 0 ] = 0.45;
        spans[ 19 ].gap[ 1 ] = 0.55;
        link_input link;
        link.name = "od19";
        link.a = 19; link.a_end = 1;    // odwrotnie: strona zwierana to sekcja z zasilaczem
        link.b = 19; link.b_end = 0;
        link.state = 2;
        auto supply { feeder( "A", 0.0, 10.0 ) };
        supply.parameters.trip_current = 3000.0;
        mapping map;
        build( spans, { supply }, map, {}, { link } );
        map.network.solve( 0.02 );
        auto tripped { false };
        double current { 0.0 };
        for( std::size_t index = 0; index < map.sources.size(); ++index ) {
            if( map.sources[ index ] == "A" ) { tripped = map.network.sources()[ index ].tripped; current = map.network.sources()[ index ].current; }
        }
        check( tripped, "uszynienie sekcji pod napieciem: wylacznik zasilacza wybija", current, 3000.0 );
    }
    // 12. przęsło naprężenia zwarte (ten sam zasilacz, bieżnia wspólna): łańcuch 2 równolegle obok łańcucha 1 na końcówce,
    // połączony tylko przez bieżnię; izolowane (inny zasilacz) - bez połączenia
    for( auto const isolated : { false, true } ) {
        std::vector<span_input> spans;
        track( spans, 10, 0.0, 0.0, []( int ) { return std::string( "A" ); } );
        track( spans, 10, 400.0, 0.25, isolated ? +[]( int ) { return std::string( "A2" ); } : +[]( int ) { return std::string( "A" ); } );
        // bieżnia wspólna: przęsła 8, 9 łańcucha 1 i 0, 1 łańcucha 2 (końce co 50 m, 0,25 m obok)
        for( int a : { 8, 9 } ) {
            for( int b : { 10, 11 } ) { spans[ a ].parallel.push_back( b ); spans[ b ].parallel.push_back( a ); }
        }
        mapping map;
        build( spans, { feeder( "A", 0.0, 10.0 ), feeder( "A2", 900.0, 10.0 ) }, map );
        map.network.add_load( map.branch[ 19 ], 500.0 );
        map.network.solve( 0.02 );
        if( isolated ) {
            near( feeder_current( map, "A2" ), 500.0, 0.01, "izolowane przeslo naprezenia: druga siec z wlasnego zasilacza" );
        }
        else {
            near( feeder_current( map, "A" ), 500.0, 0.01, "zwarte przeslo naprezenia: prad przez lacznik bieżni" );
        }
    }
    // 13. nazwa zasilacza bez wpisu w scenerii: przęsła poza obwodem (liczone po staremu)
    {
        std::vector<span_input> spans;
        track( spans, 5, 0.0, 0.0, []( int ) { return std::string( "nieznany" ); } );
        mapping map;
        build( spans, { feeder( "A", 0.0, 10.0 ) }, map );
        check( map.branch[ 0 ] < 0 && map.branch[ 4 ] < 0, "zasilacz bez wpisu: przesla poza obwodem" );
    }
    // 14. kabina sekcyjna: dwa tory po 8 km między podstacjami A (x=0) i B (x=8000), w połowie przęsła z nazwą kabiny KS;
    // pociąg 1000 A w połowie toru 1 - prąd płynie też siecią toru 2 przez szynę zbiorczą kabiny
    {
        auto const names = []( int Index ) { return std::string( Index < 78 ? "A" : Index < 82 ? "KS" : "B" ); };
        std::vector<span_input> spans;
        track( spans, 160, 0.0, 0.0, names );
        track( spans, 160, 0.0, 4.5, names );
        mapping map;
        build( spans, { feeder( "A", 0.0, 10.0 ), feeder( "B", 8000.0, 10.0 ), feeder( "KS", 4000.0, 10.0, true ) }, map );
        // zasilacze A i B przyłączone do obu torów (każdy tor to osobna część aż do kabiny, która je łączy)
        map.network.add_load( map.branch[ 80 ], 1000.0 );
        map.network.solve( 0.02 );
        auto const track2 { std::abs( map.network.branch_current( map.branch[ 160 + 40 ] ) ) };
        check( track2 > 100.0, "kabina: prad plynie tez siecia toru 2", track2, 250.0 );
        near( feeder_current( map, "A" ) + feeder_current( map, "B" ), 1000.0, 0.05, "kabina: podstacje razem = pociag" );
    }
    // 15. sieć z łańcuchów (użytkownik 2026-11-30: izolator tylko izoluje, prąd idzie łącznikami i odłącznikami): tor 40 przęseł,
    // izolatory w przęsłach 10 i 30, ten sam zasilacz wszędzie; odłącznik przez izolator 10. Zasilacz bez przyłączy - jedno miejsce
    // (przy x = 0): sekcja środkowa tylko przez odłącznik, część za izolatorem 30 bez prądu; z przyłączem przy przęśle 35 - zasilana
    {
        auto const station = []( int const State, bool const Feed ) {
            std::vector<span_input> spans;
            track( spans, 40, 0.0, 0.0, []( int ) { return std::string( "A" ); } );
            for( auto &span : spans ) { span.chain = 0; }
            for( int gapped : { 10, 30 } ) { spans[ gapped ].gap[ 0 ] = 0.45; spans[ gapped ].gap[ 1 ] = 0.55; }
            link_input link;
            link.name = "od10";
            link.a = 10; link.a_end = 0;
            link.b = 10; link.b_end = 1;
            link.state = State;
            auto supply { feeder( "A", 0.0, 10.0 ) };
            if( Feed ) { supply.feeds = { feed_input { 0, 0, 0 }, feed_input { 35, 0, 0 } }; }
            mapping map;
            build( spans, { supply }, map, {}, { link } );
            map.network.prepare();
            return std::array<bool, 3> { map.branch[ 5 ] >= 0, map.branch[ 20 ] >= 0, map.branch[ 35 ] >= 0 };
        };
        auto const closed { station( 0, false ) }, open { station( 1, false ) }, fed { station( 1, true ) };
        check( closed[ 0 ] && closed[ 1 ] && false == closed[ 2 ], "lancuch: odlacznik zamkniety - srodek zasilony, za drugim izolatorem bez pradu" );
        check( open[ 0 ] && false == open[ 1 ] && false == open[ 2 ], "lancuch: odlacznik otwarty - srodek bez pradu mimo tego samego zasilacza" );
        check( fed[ 0 ] && false == fed[ 1 ] && fed[ 2 ], "lancuch: przylacza zasilacza przy przeslach 0 i 35, srodek za otwartym odlacznikiem bez pradu" );
    }
    // 16. dwa łańcuchy (tory) stykające się końcami: bez łącznika osobno, z łącznikiem (link stanu 0) - drugi tor zasilany przez niego
    for( auto const joined : { false, true } ) {
        std::vector<span_input> spans;
        track( spans, 10, 0.0, 0.0, []( int ) { return std::string( "A" ); } );
        track( spans, 10, 500.0, 0.0, []( int ) { return std::string( "A" ); } );
        for( std::size_t item = 0; item < spans.size(); ++item ) { spans[ item ].chain = item < 10 ? 0 : 1; }
        spans[ 9 ].next[ 1 ] = 10; spans[ 9 ].nextend[ 1 ] = 0;
        spans[ 10 ].next[ 0 ] = 9; spans[ 10 ].nextend[ 0 ] = 1;
        std::vector<link_input> links;
        if( joined ) { link_input connection; connection.name = "0642"; connection.a = 5; connection.b = 15; links.push_back( connection ); }
        mapping map;
        build( spans, { feeder( "A", 0.0, 10.0 ) }, map, {}, links );
        check( map.branch[ 2 ] >= 0 && ( map.branch[ 17 ] >= 0 ) == joined, joined ? "lancuchy z lacznikiem: drugi tor zasilany" : "lancuchy bez lacznika: drugi tor bez pradu, choc styka sie koncem" );
    }
    // 17. podstacja z dwoma odpływami (użytkownik 2026-11-30, etap C): tor 1 i tor 2 osobnymi łańcuchami, każdy przez swój odpływ;
    // tor 2 uszyniony (przyłącze w stanie uszynionym) - zwarcie: wybija tylko odpływ toru 2, tor 1 dalej pod napięciem; ponowne
    // załączenie z próbą linii nie załącza na zwarcie, po wyczerpaniu prób blokada; po zdjęciu uszynienia (przebudowa ze stanem
    // wyłączników) załącza dopiero po blokadzie
    {
        auto const station = []( bool const Earthed, std::vector<breaker> const &Kept ) {
            std::vector<span_input> spans;
            track( spans, 10, 0.0, 0.0, []( int ) { return std::string( "PT" ); } );
            track( spans, 10, 0.0, 4.5, []( int ) { return std::string( "PT" ); } );
            for( std::size_t item = 0; item < spans.size(); ++item ) { spans[ item ].chain = item < 10 ? 0 : 1; }
            auto supply { feeder( "PT", 0.0, 10.0 ) };
            breaker first; first.name = "PT.10"; first.trip_current = 3000.0;
            breaker second; second.name = "PT.20"; second.trip_current = 3000.0;
            supply.outlets = { first, second };
            supply.feeds = { feed_input { 0, 0, 0, 0 }, feed_input { 10, 0, 0, 1 } };
            if( Earthed ) { supply.feeds.push_back( feed_input { 15, 0, 2, -1 } ); }
            mapping map;
            build( spans, { supply }, map, {}, {}, Kept );
            return map;
        };
        auto map { station( true, {} ) };
        map.network.solve( 0.02 );
        map.network.solve( 0.02 );
        auto const &breakers { map.network.breakers() };
        auto const track1 { map.network.branch_voltage( map.branch[ 5 ] ) };
        auto const track2 { map.network.branch_voltage( map.branch[ 15 ] ) };
        check( false == breakers[ 0 ].tripped && breakers[ 1 ].tripped && track1 > 3000.0 && track2 < 1.0, "odplywy: zwarcie na torze 2 wybija tylko jego odplyw, tor 1 pod napieciem", track1, 3300.0 );
        for( int step = 0; step < 250; ++step ) { map.network.solve( 0.02 ); }   // 5 s: trzy próby linii co 1 s
        check( breakers[ 1 ].tripped && breakers[ 1 ].locked && breakers[ 1 ].shorted, "proba linii: nie zalacza na zwarcie, po probach blokada" );
        auto again { station( false, map.network.breakers() ) };
        for( int step = 0; step < 100; ++step ) { again.network.solve( 0.02 ); }
        auto const still { again.network.breakers()[ 1 ].tripped };
        for( int step = 0; step < 3000; ++step ) { again.network.solve( 0.02 ); }   // 60 s blokady
        check( still && false == again.network.breakers()[ 1 ].tripped && again.network.branch_voltage( again.branch[ 15 ] ) > 3000.0,
            "po zdjeciu uszynienia: zalacza dopiero po blokadzie" );
    }
    // 18. uzależnienie (Głowacki s. 211): tor 20 km zasilany z obu końców odpływami dwóch podstacji; zwarcie przy podstacji A - prąd z B
    // poniżej nastawy, ale wyłącznik B współpracuje z A i wyłącza się razem
    for( auto const paired : { false, true } ) {
        std::vector<span_input> spans;
        track( spans, 400, 0.0, 0.0, []( int ) { return std::string( "A" ); } );
        for( auto &span : spans ) { span.chain = 0; }
        auto a { feeder( "A", 0.0, 10.0 ) };
        auto b { feeder( "B", 20000.0, 10.0 ) };
        breaker outa; outa.name = "A.10"; outa.trip_current = 3000.0;
        breaker outb; outb.name = "B.30"; outb.trip_current = 3000.0;
        a.outlets = { outa }; b.outlets = { outb };
        if( paired ) { a.partners = { "B.30" }; b.partners = { "A.10" }; }
        a.feeds = { feed_input { 0, 0, 0, 0 }, feed_input { 2, 0, 2, -1 } };   // zwarcie 100 m od A
        b.feeds = { feed_input { 399, 1, 0, 0 } };
        mapping map;
        build( spans, { a, b }, map );
        map.network.solve( 0.02 );
        auto const &breakers { map.network.breakers() };
        check( breakers[ 0 ].tripped && breakers[ 1 ].tripped == paired, paired ? "uzaleznienie: zwarcie przy A wylacza tez B" : "bez uzaleznienia: B (daleko, prad ponizej nastawy) zostaje" );
    }
    // wyspy do podglądu w edytorze: z zasilaczem, bez niego, ze zwarciem uszynionym
    {
        circuit c;
        std::vector<int> fed, dead, earthed;
        auto const a { chain( c, 3, R, fed ) };
        c.add_source( supply( "A", a ) );
        chain( c, 3, R, dead );
        auto const e { chain( c, 3, R, earthed ) };
        auto shorted { supply( "U", e ) };
        shorted.earth = true;
        c.add_source( shorted );
        c.prepare();
        auto const node = [ &c ]( int const Branch ) { return c.branches()[ Branch ].a; };
        check( c.island_fed( node( fed.back() ) ) && false == c.island_earthed( node( fed.back() ) ), "wyspa z zasilaczem: zasilona, bez zwarcia" );
        check( false == c.island_fed( node( dead.back() ) ) && false == c.island_earthed( node( dead.back() ) ), "wyspa bez zasilacza: nie zasilona" );
        check( false == c.island_fed( node( earthed.back() ) ) && c.island_earthed( node( earthed.back() ) ), "wyspa uszyniona: zwarcie, bez zasilacza" );
        check( c.island( node( fed.front() ) ) == c.island( node( fed.back() ) ) && c.island( node( fed.back() ) ) != c.island( node( dead.back() ) ), "wyspy: ta sama w lancuchu, rozne miedzy" );
    }
    std::printf( Failures == 0 ? "wszystko OK\n" : "BLEDY: %d\n", Failures );
    return Failures == 0 ? 0 : 1;
}
