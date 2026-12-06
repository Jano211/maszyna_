// Test solvera wysięgnika: porównanie ze złożeniami 11xx z Blendera (cantilever_ref.txt) i kontrola mechaniki.
// Uruchamiać z katalogu zawierającego world/ i tests/catenary/:  tests/catenary/tc tests/catenary/data
#include "world/catenary_cantilever.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>

struct stat_t {
    double sum { 0.0 }, max { 0.0 }; int count { 0 }; std::string worst;
    void add( double const Value, std::string const &Name ) { sum += Value * Value; ++count; if( Value > max ) { max = Value; worst = Name; } }
    double rms() const { return ( count > 0 ? std::sqrt( sum / count ) : 0.0 ); }
};

double distance( catenary::cantilever_placement const *Placement, double const Y, double const Z ) {
    return ( Placement == nullptr ? 99.0 : std::hypot( Placement->position[ 1 ] - Y, Placement->position[ 2 ] - Z ) );
}

std::vector<std::string> words( std::string const &Text ) { std::istringstream s { Text }; std::vector<std::string> list; std::string w; while( s >> w ) { list.push_back( w ); } return list; }

int main( int argc, char *argv[] ) {
    std::string const data { argc > 1 ? argv[ 1 ] : "tests/catenary/data" };
    bool failed { false };

    catenary::cantilever_catalog catalog;
    std::vector<std::string> errors;
    auto const loaded { catalog.load( data + "/traction_cantilevers.txt", errors ) && catalog.load( data + "/traction_supports.txt", errors ) };
    {
        int swing { 0 }; for( auto const &entry : catalog.schemes() ) { swing += ( entry.first.first / 100 == 11 ); }
        auto const good { loaded && errors.empty() && swing == 174 && /* 111x-114x: 163, 117x/118x: 11 */  catalog.registration_count() >= 20 && catalog.part_count() > 50 && catalog.models() == "siec_trakcyjna/components/" };
        std::printf( "katalog wysiegnikow: czesci %zu, zestawow ramion %zu, schematow %zu, bledow %zu  %s\n",
            catalog.part_count(), catalog.registration_count(), catalog.scheme_count(), errors.size(), good ? "OK" : "BLAD" );
        for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); }
        failed = failed || !good;
        if( false == loaded ) { return 1; }
    }
    {
        // zepsuty plik: każdy błąd ma dać komunikat, a poprawne wpisy po nim mają się wczytać
        catenary::cantilever_catalog broken; std::vector<std::string> messages;
        broken.parse( words(
            "smiec "
            "part a kind strut length x endpart "
            "part b kind strut length 1.0 "
            "part c kind strut length 2.0 pin 0.03 endpart "
            "part c kind strut length 3.0 endpart "
            "registration r tube 0.2 clamp 0.1 item c 0 0 0 1 0 0 0 1 endregistration "
            "registration s tube 0.2 clamp 0.1 endregistration "
            "scheme 1110 1 reach 1.45 1.75 registration brak role strut nieznana endscheme "
            "scheme 1111 1 reach 1.75 2.05 registration s mount gdzies 1 endscheme "
            "scheme 1112 1 reach 2.05 2.35 registration s role strut c endscheme "
            "rules stay_gap 0.1 endrules" ), "zly.txt", messages );
        auto const good { broken.part_count() == 1 && broken.part( "c" ) != nullptr && broken.part( "c" )->length == 2.0
            && broken.registration_count() == 1 && broken.scheme_count() == 2 && broken.scheme( 1112, 1 ) != nullptr && messages.size() >= 9
            && broken.rules.stay_gap_min == 0.10 && broken.scheme_for_reach( 1110, 1, 2.2 ) == broken.scheme( 1112, 1 ) };
        std::printf( "zepsuty plik: czesci %zu (ma byc 1), zestawow %zu (1), schematow %zu (2), komunikatow %zu  %s\n",
            broken.part_count(), broken.registration_count(), broken.scheme_count(), messages.size(), good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &m : messages ) { std::printf( "  %s\n", m.c_str() ); } }
        failed = failed || !good;
    }

    // --- porównanie ze złożeniami z Blendera
    std::ifstream reference { "tests/catenary/cantilever_ref.txt" };
    if( false == reference.is_open() ) { std::printf( "brak tests/catenary/cantilever_ref.txt\n" ); return 1; }
    // osobno karty z odsuwem do słupa (111x, 113x) i od słupa (112x, 114x): w drugich linka idzie mocno skosem,
    // a w złożeniach z Blendera uchwyt liny wisi pionowo, więc różnice są tam z założenia większe
    std::map<std::string, std::map<std::string, stat_t>> stats;
    std::map<std::string, int> warnings;
    int count { 0 }, solved { 0 }, inexact { 0 };
    std::string line;
    while( std::getline( reference, line ) ) {
        if( line.empty() || line[ 0 ] == '#' ) { continue; }
        auto const w { words( line ) };
        if( w.size() != 25 ) { std::printf( "zly wiersz wzorca: %s\n", line.c_str() ); failed = true; continue; }
        auto const value = [ & ]( std::size_t const Index ) { return ( w[ Index ] == "-" ? 0.0 : std::stod( w[ Index ] ) ); };
        auto const name { w[ 0 ] };
        auto const *scheme { catalog.scheme( std::stoi( w[ 1 ] ), std::stoi( w[ 2 ] ) ) };
        ++count;
        if( scheme == nullptr ) { std::printf( "brak schematu dla %s\n", name.c_str() ); failed = true; continue; }
        catenary::cantilever_input input;
        input.stay_mount = { value( 3 ), value( 4 ) };
        input.strut_mount = { value( 5 ), value( 6 ) };
        input.steady_mount = { value( 7 ), value( 8 ) };
        input.messenger = { value( 9 ), value( 10 ) };
        catenary::cantilever_result result;
        if( false == catenary::solve_cantilever( catalog, *scheme, input, result ) ) {
            std::printf( "%s: nie zlozony: %s\n", name.c_str(), result.warnings.empty() ? "?" : result.warnings.front().c_str() );
            failed = true; continue;
        }
        ++solved;
        for( auto const &warning : result.warnings ) {
            // do zliczania: komunikat bez nazwy wysięgnika i liczb
            auto text { warning.substr( warning.find( ": " ) + 2 ) };
            for( auto &c : text ) { if( c >= '0' && c <= '9' ) { c = '#'; } }
            ++warnings[ text ];
        }
        auto const away { ( scheme->card / 10 ) % 2 == 0 };  // 112x, 114x
        auto &group { stats[ away ? "odsuw od slupa" : "odsuw do slupa" ] };
        auto const angle { std::atan2( value( 12 ), -value( 11 ) ) };
        group[ "1 kat ukosnika [st]" ].add( std::abs( result.strut_angle - angle ) * 180.0 / 3.14159265358979, name );
        group[ "2 uchwyt glowny 4050 [cm]" ].add( 100.0 * distance( result.find( "head_clamp" ), value( 13 ), value( 14 ) ), name );
        group[ "3 uchwyt odciagu 4070 [cm]" ].add( 100.0 * distance( result.find( "stay_clamp" ), value( 15 ), value( 16 ) ), name );
        group[ "4 koncowka odciagu 4400 [cm]" ].add( 100.0 * distance( result.find( "stay_end" ), value( 21 ), value( 22 ) ), name );
        if( false == scheme->steady_mounted ) {
            group[ "5 dolny uchwyt 4050 [cm]" ].add( 100.0 * distance( result.find( "steady_clamp" ), value( 17 ), value( 18 ) ), name );
            group[ "6 hak wysiegu pomocniczego [cm]" ].add( 100.0 * distance( result.find( "steady" ), value( 19 ), value( 20 ) ), name );
        }
        group[ "7 obejma linki 4210 [cm]" ].add( 100.0 * distance( result.find( "cord_clamp" ), value( 23 ), value( 24 ) ), name );

        // mechanika ma się zamykać co do milimetra: odciąg w jednej linii i o długości z katalogu,
        // lina nośna w uchwycie, ucho dolnego uchwytu w haku wysięgu pomocniczego
        auto const *stayinsulator { result.find( "stay_insulator" ) };
        auto const *stayend { result.find( "stay_end" ) };
        auto const *hook { result.find( "messenger_clamp" ) };
        auto const *part { catalog.part( scheme->roles.at( "stay" ) ) };
        auto const *end { catalog.part( scheme->roles.at( "stay_end" ) ) };
        auto const *clamp { catalog.part( scheme->roles.at( "messenger_clamp" ) ) };
        auto const chain { catalog.part( scheme->roles.at( "stay_insulator" ) )->length + part->length + end->holes[ result.stay_hole ] };
        auto const span { std::hypot( stayend->position[ 1 ] - stayinsulator->position[ 1 ], stayend->position[ 2 ] - stayinsulator->position[ 2 ] ) };
        // uchwyt liny stoi zerem w osi liny nośnej, a jego hak wypada w uchu uchwytu głównego: 7 cm od osi ukośnika
        auto const hang { std::hypot( hook->position[ 1 ] - input.messenger.y, hook->position[ 2 ] - input.messenger.z ) };
        auto const *head { result.find( "head_clamp" ) };
        auto const tilt { std::atan2( -hook->rotation[ 5 ], hook->rotation[ 4 ] ) };
        auto const hooky { hook->position[ 1 ] + clamp->hook[ 0 ] * std::cos( tilt ) - clamp->hook[ 1 ] * std::sin( tilt ) };
        auto const hookz { hook->position[ 2 ] + clamp->hook[ 0 ] * std::sin( tilt ) + clamp->hook[ 1 ] * std::cos( tilt ) };
        auto exact { std::abs( chain - span ) < 1e-4 && hang < 1e-9
            && std::abs( std::hypot( head->position[ 1 ] - hooky, head->position[ 2 ] - hookz ) - catalog.part( scheme->roles.at( "head_clamp" ) )->eye ) < 1e-6 };
        if( false == scheme->steady_mounted ) {
            // ucho dolnego uchwytu: w odległości "eye" od osi ukośnika, w haku
            auto const *low { result.find( "steady_clamp" ) };
            auto const *steady { result.find( "steady" ) };
            // na uchu leży punkt "hook" wysięgu pomocniczego (rura pozioma, Y części w stronę konstrukcji)
            auto const contact { steady->position[ 1 ] + catalog.part( scheme->roles.at( "steady" ) )->hook[ 0 ] };
            exact = exact && std::abs( std::hypot( low->position[ 1 ] - contact, low->position[ 2 ] - steady->position[ 2 ] ) - catalog.part( scheme->roles.at( "steady_clamp" ) )->eye ) < 1e-6;
        }
        if( false == exact ) { ++inexact; std::printf( "%s: mechanika sie nie zamyka (odciag %.4f / %.4f, lina %.4f)\n", name.c_str(), chain, span, hang ); }
    }
    std::printf( "zlozenia z Blendera: %d, zlozonych %d, z niedomknieta mechanika %d  %s\n", count, solved, inexact, ( count == 163 && solved == count && inexact == 0 ) ? "OK" : "BLAD" );
    failed = failed || count != 163 || solved != count || inexact != 0;
    for( auto const &group : stats ) {
        std::printf( "  %s:\n", group.first.c_str() );
        for( auto const &stat : group.second ) {
            std::printf( "    %-34s sr.kw. %6.2f  najw. %6.2f (%s)\n", stat.first.c_str() + 2, stat.second.rms(), stat.second.max, stat.second.worst.c_str() );
        }
    }
    std::printf( "  ostrzezenia solvera przy wymiarach ze zlozen:\n" );
    if( warnings.empty() ) { std::printf( "    brak\n" ); }
    for( auto const &warning : warnings ) { std::printf( "    %3d x %s\n", warning.second, warning.first.c_str() ); }
    {
        // progi: do słupa solver ma trafiać w ręczne złożenia co do paru centymetrów; odciąg jest w złożeniach
        // dopasowany na oko (końcówka 4400 nie trafia w sworzeń uchwytu), więc tam próg jest luźniejszy
        auto &to { stats[ "odsuw do slupa" ] }; auto &away { stats[ "odsuw od slupa" ] };
        auto const good { to[ "1 kat ukosnika [st]" ].max < 1.0 && to[ "2 uchwyt glowny 4050 [cm]" ].max < 3.0 && to[ "5 dolny uchwyt 4050 [cm]" ].max < 3.0
            && to[ "6 hak wysiegu pomocniczego [cm]" ].max < 5.5 /* hak leży krawędzią na krawędzi ucha, w złożeniach osią w osi: 3 cm różnicy */ && to[ "3 uchwyt odciagu 4070 [cm]" ].max < 15.0
            && away[ "1 kat ukosnika [st]" ].max < 2.0 && away[ "2 uchwyt glowny 4050 [cm]" ].max < 9.0 && away[ "3 uchwyt odciagu 4070 [cm]" ].max < 20.0 };
        std::printf( "zgodnosc ze zlozeniami  %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }

    // --- całe pasmo A każdej karty: zaczepy izolatorów od 20 cm przed dolną granicą pasma do 10 cm za nią
    // (mocowanie do słupa zabiera ok. 20 cm), co 5 cm. Wynik jest informacją, nie warunkiem testu
    {
        std::map<std::string, int> sweep; int cases { 0 }, clean { 0 };
        for( auto const &entry : catalog.schemes() ) {
            auto const &scheme { entry.second };
            for( int step = -4; step <= 2; ++step ) {
                catenary::cantilever_result result;
                ++cases;
                if( false == catenary::solve_cantilever( catalog, scheme, catenary::cantilever_nominal_input( scheme, scheme.reach_min + 0.05 * step ), result ) ) { ++sweep[ "nie zlozony" ]; continue; }
                if( result.warnings.empty() ) { ++clean; }
                for( auto const &warning : result.warnings ) {
                    auto text { warning.substr( warning.find( ": " ) + 2 ) };
                    for( auto &c : text ) { if( c >= '0' && c <= '9' ) { c = '#'; } }
                    auto const quote { text.find( '"' ) };
                    if( quote != std::string::npos ) { auto const close { text.find( '"', quote + 1 ) }; if( close != std::string::npos ) { text.erase( quote, close - quote + 1 ); } }
                    ++sweep[ text ];
                }
            }
        }
        std::printf( "pasmo A (zaczepy od -20 do +10 cm wokol dolnej granicy): przypadkow %d, bez ostrzezen %d\n", cases, clean );
        for( auto const &warning : sweep ) { std::printf( "    %4d x %s\n", warning.second, warning.first.c_str() ); }
    }

    // --- przeliczenie na układ scenerii: to, co symulator zrobi z kątami i skalą wpisu node model, ma dać
    // te same punkty, co macierz części w układzie wysięgnika obróconym o kierunek do konstrukcji
    {
        auto worst { 0.0 }; int checked { 0 };
        double const samples[ 4 ][ 3 ] { { 0.3, -1.1, 0.2 }, { -0.05, 0.4, -0.07 }, { 0.0, 0.0, 1.0 }, { 1.0, 0.0, 0.0 } };
        for( auto const heading : { 0.0, 0.7, -2.4, 3.1 } ) {
            for( auto const card : { 1110, 1113, 1124, 1141, 1203 } ) {
                auto const *scheme { catalog.scheme( card, 1 ) };
                catenary::cantilever_result result;
                if( scheme == nullptr || false == catenary::solve_cantilever( catalog, *scheme, catenary::cantilever_nominal_input( *scheme, scheme->reach_min ), result ) ) { failed = true; continue; }
                for( auto const &placement : result.parts ) {
                    auto const part { catenary::cantilever_to_scene( placement, heading ) };
                    auto const rad { 3.14159265358979323846 / 180.0 };
                    auto const cy { std::cos( part.angles[ 1 ] * rad ) }, sy { std::sin( part.angles[ 1 ] * rad ) };
                    auto const cx { std::cos( part.angles[ 0 ] * rad ) }, sx { std::sin( part.angles[ 0 ] * rad ) };
                    auto const cz { std::cos( part.angles[ 2 ] * rad ) }, sz { std::sin( part.angles[ 2 ] * rad ) };
                    for( auto const &sample : samples ) {
                        // symulator: wierzchołek pliku ( x, y, z ) staje się ( -x, z, y ), potem skala, obroty Z, X, Y i przesunięcie
                        double v[ 3 ] { -sample[ 0 ] * part.scale[ 0 ], sample[ 2 ] * part.scale[ 1 ], sample[ 1 ] * part.scale[ 2 ] };
                        double a[ 3 ] { v[ 0 ] * cz - v[ 1 ] * sz, v[ 0 ] * sz + v[ 1 ] * cz, v[ 2 ] };
                        double b[ 3 ] { a[ 0 ], a[ 1 ] * cx - a[ 2 ] * sx, a[ 1 ] * sx + a[ 2 ] * cx };
                        double const simulator[ 3 ] { b[ 0 ] * cy + b[ 2 ] * sy + part.offset[ 0 ], b[ 1 ] + part.offset[ 1 ], -b[ 0 ] * sy + b[ 2 ] * cy + part.offset[ 2 ] };
                        // solver: punkt w układzie wysięgnika, potem zamiana osi i obrót o kierunek do konstrukcji
                        auto const &r { placement.rotation };
                        double const s[ 3 ] { sample[ 0 ] * placement.scale[ 0 ], sample[ 1 ] * placement.scale[ 1 ], sample[ 2 ] * placement.scale[ 2 ] };
                        double const c[ 3 ] {
                            r[ 0 ] * s[ 0 ] + r[ 1 ] * s[ 1 ] + r[ 2 ] * s[ 2 ] + placement.position[ 0 ],
                            r[ 3 ] * s[ 0 ] + r[ 4 ] * s[ 1 ] + r[ 5 ] * s[ 2 ] + placement.position[ 1 ],
                            r[ 6 ] * s[ 0 ] + r[ 7 ] * s[ 1 ] + r[ 8 ] * s[ 2 ] + placement.position[ 2 ] };
                        auto const ch { std::cos( heading ) }, sh { std::sin( heading ) };
                        double const expected[ 3 ] { -c[ 0 ] * ch + c[ 1 ] * sh, c[ 2 ], c[ 0 ] * sh + c[ 1 ] * ch };
                        for( int axis = 0; axis < 3; ++axis ) { worst = std::max( worst, std::abs( simulator[ axis ] - expected[ axis ] ) ); }
                        ++checked;
                    }
                }
            }
        }
        auto const good { checked > 500 && worst < 1e-9 };
        std::printf( "przeliczenie na uklad scenerii: punktow %d, najwieksza roznica %.1e m  %s\n", checked, worst, good ? "OK" : "BLAD" );
        failed = failed || !good;
    }

    {
        // parasol: ta sama rola po obu stronach (4640/4650) i ukośnik jednej strony z odciągiem drugiej (4670: śruby 4610 przy
        // ukośniku, nakrętki 4650 przy odciągu)
        auto const *pole { catalog.pole( "1701" ) };
        catenary::cantilever_result a, b;
        a.values = { { "mount.stay", 7.30 }, { "mount.strut", 6.20 } };
        b.values = { { "mount.stay", 6.25 }, { "mount.strut", 5.50 } };
        catenary::cantilever_umbrella sa, sb;
        if( pole != nullptr ) { catenary::umbrella_mounts( catalog, *pole, a, b, sa, sb ); }
        auto const cross { pole != nullptr && sa.shared.size() == 1 && sb.shared.size() == 1 && std::abs( sa.shared[ "strut" ] - 6.225 ) < 1e-9
            && std::abs( sb.shared[ "stay" ] - 6.225 ) < 1e-9 && sa.nuts.empty() && sb.nuts.size() == 1 && sb.nuts.count( "stay" ) };
        b.values = { { "mount.stay", 7.25 }, { "mount.strut", 6.15 } };
        if( pole != nullptr ) { catenary::umbrella_mounts( catalog, *pole, a, b, sa, sb ); }
        auto const same { sa.shared.size() == 2 && sb.shared.size() == 2 && sa.nuts.empty() && sb.nuts.size() == 2 };
        std::printf( "parasol: mocowanie 4670 %s, mocowania 4640/4650 %s\n", cross ? "OK" : "BLAD", same ? "OK" : "BLAD" );
        failed = failed || !cross || !same;
    }

    {
        // wysięgniki rozstawione: słup z konsolą 4890-02, płaszczyzna wysięgnika na punkcie mount_1 (oś słupa w X = -0,594);
        // pierwsza strona stawia słup, konsole (ukośnik i odciąg) z tyłami 4890-05, mocowania -06 w X = 0 bliżej toru o 0,077 m
        auto const *base { catalog.pole( "1701" ) };
        auto const *scheme { catalog.scheme( 1113, 1 ) };
        auto good { base != nullptr && scheme != nullptr };
        if( good ) {
            auto pole { *base };
            pole.console = "4890-02";
            catenary::cantilever_umbrella first, second;
            first.spread = second.spread = true;
            first.console_x = -0.59374;
            second.console_x = 0.59425;
            second.pole = second.console_parts = false;
            auto const input { catenary::cantilever_nominal_input( *scheme, 2.5 ) };
            catenary::cantilever_result a, b, alone;
            auto const solved { catenary::solve_cantilever_on_pole( catalog, *scheme, pole, 2.5 + 0.5 * pole.depth( 6.0 ), -5.6, input.messenger, {}, first, a )
                && catenary::solve_cantilever_on_pole( catalog, *scheme, pole, 2.5 + 0.5 * pole.depth( 6.0 ), -5.6, input.messenger, {}, second, b )
                && catenary::solve_cantilever_on_pole( catalog, *scheme, pole, 2.5 + 0.5 * pole.depth( 6.0 ), -5.6, input.messenger, {}, alone ) };
            auto const count = []( catenary::cantilever_result const &R, std::string const &Part ) { return std::count_if( R.parts.begin(), R.parts.end(), [ & ]( auto const &P ) { return P.part == Part; } ); };
            auto const *polepart { a.find( "pole" ) };
            auto const *strutmount { a.find( "strut_mount" ) }, *strutalone { alone.find( "strut_mount" ) };
            good = solved && count( a, "4890-02" ) == 2 && count( a, "4890-05" ) == 2 && count( b, "4890-02" ) == 0 && b.find( "pole" ) == nullptr
                && polepart != nullptr && std::abs( polepart->position[ 0 ] + 0.59374 ) < 1e-9 && strutmount != nullptr && strutmount->part == "4610-06"
                && std::abs( strutmount->position[ 0 ] ) < 1e-9 && strutalone != nullptr && std::abs( strutalone->position[ 1 ] - strutmount->position[ 1 ] - 0.07684 ) < 1e-9
                && count( a, "4610-20" ) == 0;
            catenary::cantilever_umbrella sa, sb;
            a.values = { { "mount.stay", 7.30 }, { "mount.strut", 6.20 } };
            b.values = { { "mount.stay", 7.20 }, { "mount.strut", 6.40 } };
            catenary::spread_mounts( pole, a, b, sa, sb );
            good = good && std::abs( sa.shared[ "strut" ] - 6.30 ) < 1e-9 && std::abs( sb.shared[ "stay" ] - 7.25 ) < 1e-9;
            for( auto const &w : a.warnings ) { std::printf( "  %s\n", w.c_str() ); }
        }
        std::printf( "wysiegniki rozstawione na konsoli 4890: %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    {
        // rozstawione wysięgi pomocnicze 0167 na belce 4690-01 (karta 33-0519): tylko mocowanie wysięgu 4630-06 na belce, bez
        // mocowań ukośnika i odciągu; oś słupa 0,785 m od płaszczyzny wysięgu
        auto const *pole { catalog.pole( "1611-12" ) };
        auto const *scheme { catalog.scheme( 167, 2 ) };
        auto good { pole != nullptr && scheme != nullptr && pole->steady_console == "4690-01" };
        if( good ) {
            catenary::cantilever_umbrella side;
            side.spread = true;
            side.console_x = -0.785;
            auto const input { catenary::cantilever_nominal_input( *scheme, 2.0 ) };
            catenary::cantilever_result result;
            good = catenary::solve_cantilever_on_pole( catalog, *scheme, *pole, 2.0 + 0.5 * pole->depth( 6.0 ), -5.6, input.messenger, {}, side, result );
            auto const count = [ & ]( std::string const &Part ) { return std::count_if( result.parts.begin(), result.parts.end(), [ & ]( auto const &P ) { return P.part == Part; } ); };
            auto const *beam { result.find( "steady_console" ) };
            good = good && count( "4690-01" ) == 1 && count( "4630-06" ) == 1 && count( "4610-06" ) == 0 && count( "4620-06" ) == 0 && count( "4890-03" ) == 0
                && beam != nullptr && std::abs( beam->position[ 0 ] + 0.785 ) < 1e-9;
            for( auto const &w : result.warnings ) { std::printf( "  %s\n", w.c_str() ); }
            // linka pionowo pod linę nośną odsuniętą od przewodu o 0,20 m w stronę słupa (obejma 4210 przesuwa się po rurze)
            auto rope { input.messenger };
            rope.y += 0.20;
            catenary::cantilever_result moved;
            auto const solvedmoved { catenary::solve_cantilever_on_pole( catalog, *scheme, *pole, 2.0 + 0.5 * pole->depth( 6.0 ), -5.6, rope, {}, side, moved ) };
            auto const *cord { moved.find( "cord" ) };
            if( cord != nullptr ) { std::printf( "  linka 0167: y %.4f, lina %.4f\n", cord->position[ 1 ], rope.y ); }
            good = good && solvedmoved && cord != nullptr && std::abs( cord->position[ 1 ] - rope.y ) < 1e-6;
        }
        std::printf( "rozstawione wysiegi pomocnicze 0167 na belce 4690: %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    {
        // to samo na słupie bramki 3111 (kratowy 600): belka 4690-04 z wpisu "steady_console" masztu (2026-11-19)
        auto const *pole { catalog.pole( "3111" ) };
        auto const *scheme { catalog.scheme( 167, 2 ) };
        auto good { pole != nullptr && scheme != nullptr && pole->steady_console == "4690-04" };
        if( good ) {
            catenary::cantilever_umbrella side;
            side.spread = true;
            side.console_x = -0.785;
            auto const input { catenary::cantilever_nominal_input( *scheme, 2.0 ) };
            catenary::cantilever_result result;
            good = catenary::solve_cantilever_on_pole( catalog, *scheme, *pole, 2.0 + 0.5 * pole->depth( 6.0 ), -5.6, input.messenger, {}, side, result );
            auto const count = [ & ]( std::string const &Part ) { return std::count_if( result.parts.begin(), result.parts.end(), [ & ]( auto const &P ) { return P.part == Part; } ); };
            good = good && count( "4690-04" ) == 1;
            for( auto const &w : result.warnings ) { std::printf( "  %s\n", w.c_str() ); }
        }
        std::printf( "rozstawione wysiegi pomocnicze 0167 na belce 4690-04 slupa bramki 3111: %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }

    {
        // zwis 4850 na dźwigarze skośnym do toru (Jan 2026-10-26): słup z mocowaniami obrócony wokół swojej osi o turn, reszta
        // wysięgnika bez zmian; mocowania po obrocie w tej samej odległości od osi zwisu
        auto const *pole { catalog.pole( "4850-4" ) };
        auto const *scheme { catalog.scheme_for_reach( 1110, 5, 2.0 ) };
        auto good { pole != nullptr && scheme != nullptr };
        if( good ) {
            auto const input { catenary::cantilever_nominal_input( *scheme, 2.0 ) };
            auto const distance { 2.0 + 0.5 * pole->depth( 0.0 ) };
            catenary::cantilever_umbrella straight, turned;
            turned.turn = 8.0;
            catenary::cantilever_result a, b;
            auto const solved { catenary::solve_cantilever_on_pole( catalog, *scheme, *pole, distance, 1.75, input.messenger, {}, straight, a )
                && catenary::solve_cantilever_on_pole( catalog, *scheme, *pole, distance, 1.75, input.messenger, {}, turned, b ) };
            auto const *pa { a.find( "pole" ) }, *pb { b.find( "pole" ) };
            auto const *ma { a.find( "strut_mount" ) }, *mb { b.find( "strut_mount" ) };
            auto const *sa { a.find( "strut" ) }, *sb { b.find( "strut" ) };
            good = solved && pa != nullptr && pb != nullptr && ma != nullptr && mb != nullptr && sa != nullptr && sb != nullptr;
            if( good ) {
                auto const radius = []( catenary::cantilever_placement const *P, double D ) { return std::hypot( P->position[ 0 ], P->position[ 1 ] - D ); };
                auto const angle { std::atan2( mb->position[ 0 ], -( mb->position[ 1 ] - distance ) ) * 180.0 / 3.14159265358979323846 };
                good = std::abs( radius( ma, distance ) - radius( mb, distance ) ) < 1e-9 && std::abs( std::abs( angle ) - 8.0 ) < 1e-6
                    && std::abs( sa->position[ 1 ] - sb->position[ 1 ] ) < 1e-9 && b.values.count( "pole.turn" ) == 1;
                std::printf( "  zwis obrocony: mocowanie ukosnika X %.4f (bylo %.4f), kat %.2f\n", mb->position[ 0 ], ma->position[ 0 ], angle );
            }
        }
        std::printf( "zwis rowno z dzwigarem skosnym (turn): %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }

    {
        // przechył słupa 1° w stronę toru: słup i mocowania obrócone wokół podstawy, mocowanie ukośnika bliżej toru o ok. h sin 1°
        auto const *pole { catalog.pole( "1611-11" ) };
        auto const *scheme { catalog.scheme_for_reach( 1110, 1, 2.0 ) };
        auto good { pole != nullptr && scheme != nullptr };
        if( good ) {
            auto const input { catenary::cantilever_nominal_input( *scheme, 2.0 ) };
            auto const distance { 2.0 + 0.5 * pole->depth( 5.6 ) };
            catenary::cantilever_umbrella upright, leaning;
            leaning.lean = 1.0;
            catenary::cantilever_result a, b;
            good = catenary::solve_cantilever_on_pole( catalog, *scheme, *pole, distance, -5.6, input.messenger, {}, upright, a )
                && catenary::solve_cantilever_on_pole( catalog, *scheme, *pole, distance, -5.6, input.messenger, {}, leaning, b );
            auto const *ma { a.find( "strut_mount" ) }, *mb { b.find( "strut_mount" ) }, *pb { b.find( "pole" ) };
            good = good && ma != nullptr && mb != nullptr && pb != nullptr;
            if( good ) {
                auto const height { ma->position[ 2 ] + 5.6 };
                auto const shift { ma->position[ 1 ] - mb->position[ 1 ] };
                std::printf( "  przechyl 1 st.: mocowanie ukosnika %.3f m nad glowka, blizej toru o %.4f m (h sin = %.4f)\n", height, shift, height * std::sin( 3.14159265358979323846 / 180.0 ) );
                good = std::abs( shift - ( ( ma->position[ 1 ] - distance ) * ( 1.0 - std::cos( 3.14159265358979323846 / 180.0 ) ) + height * std::sin( 3.14159265358979323846 / 180.0 ) ) ) < 1e-6
                    && std::abs( pb->rotation[ 4 ] - std::cos( 3.14159265358979323846 / 180.0 ) ) < 1e-9 && b.values.count( "pole.lean" ) == 1;
            }
        }
        std::printf( "przechyl slupa w strone toru (lean): %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }

    // --- zastrzał 6506 (z 102x) dokładany do wysięgników rurowych (nadpisania link, link_clamp, link_cord_clamp): w środku pasma A
    // każdej karty z ukośnikiem i wysięgiem pomocniczym; płaskownik prawie pionowo, długość 0,15 m między otworami, obejma na
    // wysięgu pomocniczym, uchwyt na ukośniku. Teowniki i karty bez wysięgu pomocniczego - poza testem
    {
        int tried { 0 }, fitted { 0 };
        double worst_foot { 0.0 }, worst_tilt { 0.0 };
        std::map<std::string, std::vector<int>> missed;
        auto good { true };
        for( auto const &entry : catalog.schemes() ) {
            auto const &scheme { entry.second };
            if( scheme.assembly.compare( 0, 3, "tee" ) == 0 || scheme.assembly.compare( 0, 3, "aux" ) == 0 || scheme.assembly == "double_net" ) { continue; }
            auto input { catenary::cantilever_nominal_input( scheme, 0.5 * ( scheme.reach_min + scheme.reach_max ) ) };
            catenary::cantilever_result plain;
            if( false == catenary::solve_cantilever( catalog, scheme, input, plain ) || plain.find( "strut" ) == nullptr || plain.find( "steady" ) == nullptr ) { continue; }
            input.overrides = { { "link", "6506-01" }, { "link_clamp", "4760-01" }, { "link_cord_clamp", "4210-02" } };
            catenary::cantilever_result braced;
            ++tried;
            if( false == catenary::solve_cantilever( catalog, scheme, input, braced ) ) { good = false; missed[ "nie zlozony" ].push_back( scheme.card ); continue; }
            auto const *link { braced.find( "link" ) }, *top { braced.find( "link_clamp" ) }, *foot { braced.find( "link_cord_clamp" ) };
            if( link == nullptr || top == nullptr || foot == nullptr ) {
                // bez zastrzału: reszta wysięgnika jak bez opcji
                good = good && braced.parts.size() == plain.parts.size();
                auto reason { braced.warnings.empty() ? std::string( "?" ) : braced.warnings.back() };
                reason = reason.substr( reason.find( "(" ) == std::string::npos ? 0 : reason.find( "(" ) );
                for( auto &c : reason ) { if( c >= '0' && c <= '9' ) { c = '#'; } }
                missed[ reason.substr( 0, 90 ) ].push_back( scheme.card );
                continue;
            }
            ++fitted;
            good = good && braced.parts.size() == plain.parts.size() + 3;
            // dolny otwór płaskownika w uchu obejmy 4210-02 (0,041 m od osi wysięgu pomocniczego), górny w uchu 4760 (0,0462 m)
            auto const *rod { catalog.part( link->part ) };
            double const upper[ 2 ] { link->position[ 1 ] + link->rotation[ 4 ] * rod->length, link->position[ 2 ] + link->rotation[ 7 ] * rod->length };
            auto const miss { std::max( std::abs( std::hypot( link->position[ 1 ] - foot->position[ 1 ], link->position[ 2 ] - foot->position[ 2 ] ) - 0.041 ),
                std::abs( std::hypot( upper[ 0 ] - top->position[ 1 ], upper[ 1 ] - top->position[ 2 ] ) - 0.0462 ) ) };
            worst_foot = std::max( worst_foot, miss );
            worst_tilt = std::max( worst_tilt, std::atan2( std::abs( link->rotation[ 4 ] ), link->rotation[ 7 ] ) * 180.0 / 3.14159265358979323846 );
            good = good && miss < 0.005;
        }
        std::printf( "zastrzal 6506 na wysiegnikach rurowych: kart z ukosnikiem i wysiegiem pomocniczym %d, zastrzal wszedl %d; otwory najdalej %.4f m od uszu, plaskownik do %.1f st. od pionu\n", tried, fitted, worst_foot, worst_tilt );
        for( auto const &miss : missed ) {
            std::string cards;
            for( std::size_t k = 0; k < miss.second.size() && k < 12; ++k ) { cards += " " + std::to_string( miss.second[ k ] ); }
            std::printf( "    %3d x %s:%s\n", static_cast<int>( miss.second.size() ), miss.first.c_str(), cards.c_str() );
        }
        std::printf( "zastrzal 6506 jako opcja: %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }

    // --- wskaźnik We (karta 13-2100): tablica pionowo, dolny otwór 0,041 m nad osią wysięgu pomocniczego (ucho 4210-02), górny 0,762 m
    // wyżej, 0,0462 m pod osią ukośnika (ucho 4760-01); lico w +X albo -X. Gdy się nie mieści - wysięgnik bez wskaźnika
    for( auto const above : { false, true } ) {
        int tried { 0 }, fitted { 0 }, hooked { 0 };
        double worst { 0.0 };
        auto good { true };
        std::map<std::string, int> missed;
        for( auto const &entry : catalog.schemes() ) {
            auto const &scheme { entry.second };
            if( scheme.assembly.compare( 0, 3, "tee" ) == 0 || scheme.assembly.compare( 0, 3, "aux" ) == 0 || scheme.assembly == "double_net" ) { continue; }
            auto input { catenary::cantilever_nominal_input( scheme, 0.5 * ( scheme.reach_min + scheme.reach_max ) ) };
            catenary::cantilever_result plain;
            if( false == catenary::solve_cantilever( catalog, scheme, input, plain ) || plain.find( "strut" ) == nullptr || plain.find( "steady" ) == nullptr ) { continue; }
            auto const back { ( tried % 2 ) == 1 };
            input.overrides = { { "#sign", back ? "-1" : "1" }, { "#sign_height", "0.762" }, { "#sign_model", "pkp/wskazniki/we4a" }, { "#sign_above", above ? "1" : "0" } };
            catenary::cantilever_result signed_;
            ++tried;
            if( false == catenary::solve_cantilever( catalog, scheme, input, signed_ ) ) { good = false; continue; }
            auto const *plate { signed_.find( "sign" ) }, *top { signed_.find( "sign_clamp" ) }, *foot { signed_.find( "sign_cord_clamp" ) }, *bar { signed_.find( "sign_bar" ) };
            auto const hook { bar != nullptr && bar->scale[ 0 ] > 0.0 };
            if( plate == nullptr || foot == nullptr || bar == nullptr || ( top == nullptr && !hook ) ) {
                good = good && signed_.parts.size() == plain.parts.size() && nullptr == plate && nullptr == top && nullptr == foot;
                auto reason { signed_.warnings.empty() ? std::string( "?" ) : signed_.warnings.back() };
                reason = reason.substr( reason.find( "(" ) == std::string::npos ? 0 : reason.find( "(" ) );
                ++missed[ reason.substr( 0, 90 ) ];
                continue;
            }
            ++fitted;
            good = good && signed_.parts.size() == plain.parts.size() + ( hook ? 3 : 4 ) && plate->model == "pkp/wskazniki/we4a";
            // lico (-Y części) w stronę +X albo -X, pion części wzdłuż Z
            good = good && std::abs( -plate->rotation[ 1 ] - ( back ? -1.0 : 1.0 ) ) < 1e-9 && std::abs( plate->rotation[ 8 ] - 1.0 ) < 1e-9;
            // końce płaskownika 15 mm za uszami uchwytów (hak: góra na osi pręta), tablica na jego długości
            auto const lowz { bar->position[ 2 ] + 0.015 }, highz { bar->position[ 2 ] + bar->scale[ 2 ] - ( hook ? 0.0 : 0.015 ) };
            auto miss { std::abs( std::hypot( bar->position[ 1 ] - foot->position[ 1 ], lowz - foot->position[ 2 ] ) - ( above ? 0.0462 : 0.041 ) ) };
            if( hook ) {
                auto const *rod { signed_.find( "stay" ) };
                auto const dy { bar->position[ 1 ] - rod->position[ 1 ] }, dz { highz - rod->position[ 2 ] };
                miss = std::max( miss, std::abs( dy * -rod->rotation[ 7 ] - dz * -rod->rotation[ 4 ] ) );     // pręt biegnie w -Y części
                ++hooked;
            }
            else { miss = std::max( miss, std::abs( std::hypot( bar->position[ 1 ] - top->position[ 1 ], highz - top->position[ 2 ] ) - 0.0462 ) ); }
            good = good && plate->position[ 2 ] >= lowz - 1e-6 && plate->position[ 2 ] + 0.762 <= highz + 1e-6;
            worst = std::max( worst, miss );
            good = good && miss < 0.005;
        }
        std::printf( "wskaznik We na wysiegnikach rurowych: kart %d, wskaznik wszedl %d (%s, na haku %d); plaskownik najdalej %.4f m od uszu\n", tried, fitted, above ? "nad ukosnikiem" : "pod ukosnikiem", hooked, worst );
        for( auto const &miss : missed ) { std::printf( "    %3d x %s\n", miss.second, miss.first.c_str() ); }
        good = good && fitted > 0;
        std::printf( "wskaznik We jako opcja: %s\n", good ? "OK" : "BLAD" );
        failed = failed || !good;
    }

    std::printf( failed ? "TEST NIE PRZESZEDL\n" : "wszystko OK\n" );
    return failed ? 1 : 0;
}
