// Test rozbioru pliku podwieszeń i rejestru konstrukcji wsporczych
#include "world/catenary_suspension.h"
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>

std::vector<std::string> words( std::string const &Text ) { std::istringstream s { Text }; std::vector<std::string> list; std::string w; while( s >> w ) { list.push_back( w ); } return list; }

int main() {
    bool failed { false };
    {
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "skin wysiegniki/ocynk "
            "node 1000 0 wys_17 suspension support slup_17 scheme 1110 2 messenger td_t2_016 td_t2_017 contact td_t2_016 td_t2_017 insulators plastic override strut_insulator 7100-1p endsuspension "
            "node 1000 0 none suspension support slup_18 contact td_t2_017 skin wysiegniki/stary endsuspension "
            "node 1000 0 wys_19 suspension support bramka_3 messenger a b contact a b c d endsuspension" ), "test.scm", file, errors );
        auto const good { errors.empty() && file.skin == "wysiegniki/ocynk" && file.entries.size() == 3
            && file.entries[ 0 ].name == "wys_17" && file.entries[ 0 ].support == "slup_17" && file.entries[ 0 ].card == 1110 && file.entries[ 0 ].execution == 2
            && file.entries[ 0 ].messenger.size() == 2 && file.entries[ 0 ].contact.size() == 2 && file.entries[ 0 ].insulators == "plastic"
            && file.entries[ 0 ].overrides.size() == 1 && file.entries[ 0 ].overrides[ 0 ].second == "7100-1p" && file.entries[ 0 ].range_max == 1000
            && file.entries[ 1 ].name.empty() && file.entries[ 1 ].messenger.empty() && file.entries[ 1 ].skin == "wysiegniki/stary" && file.entries[ 1 ].card == 0
            && file.entries[ 2 ].contact.size() == 4 };
        std::printf( "poprawny plik podwieszen: wpisow %zu, bledow %zu  %s\n", file.entries.size(), errors.size(), good ? "OK" : "BLAD" );
        for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); }
        failed = failed || !good;
    }
    {
        // każdy błędny wpis ma dać komunikat i zostać pominięty, a poprawne po nim mają się wczytać
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "smiec "
            "node 1000 0 a suspension contact p1 endsuspension "                        // brak support
            "node 1000 0 b suspension support s messenger p1 p2 p3 endsuspension "      // trzy liny
            "node 1000 0 c suspension support s endsuspension "                         // bez przęseł
            "node 1000 0 d suspension support s contact p1 scheme abc 2 endsuspension " // zły schemat
            "node 1000 0 e suspension support s contact p1 "                            // brak endsuspension
            "node 1000 0 f model 0 0 0 0 slup.t3d none endmodel "                       // inny typ wpisu
            "node 1000 0 g suspension support s contact p1 endsuspension "
            "node 1000 0 g suspension support s contact p2 endsuspension "              // powtórzona nazwa
            "node 1000 0 h suspension support s contact p1 endsuspension" ), "zly.scm", file, errors );
        auto const good { file.entries.size() == 2 && file.entries[ 0 ].name == "g" && file.entries[ 1 ].name == "h" && errors.size() >= 8 };
        std::printf( "bledny plik podwieszen: wpisow %zu (maja byc 2), komunikatow %zu  %s\n", file.entries.size(), errors.size(), good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } }
        failed = failed || !good;
    }
    {
        // wpisy z punktami podanymi wprost: bez konstrukcji i przęseł, za to ze schematem i kompletem punktów
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "node 1000 0 none suspension scheme 1113 1 at 0.087 5.8 170.247 attach -2.013 5.8 170.247 endsuspension "
            "node 800 0 w2 suspension scheme 1124 1 at 0.687 5.8 100.2 rope 0.687 7.5 100.2 attach -2.0 0 100.2 skin wysiegniki/stary endsuspension "
            "node 1000 0 w3 suspension scheme 1113 1 at 0 5.8 0 endsuspension "              // brak attach
            "node 1000 0 w4 suspension at 0 5.8 0 attach -2 0 0 endsuspension "             // brak schematu
            "node 1000 0 w5 suspension scheme 1113 1 at 0 5.8 attach -2 0 0 endsuspension"  // dwie liczby zamiast trzech
            ), "punkty.scm", file, errors );
        auto const good { file.entries.size() == 2 && errors.size() == 3
            && file.entries[ 0 ].has_at && file.entries[ 0 ].has_attach && false == file.entries[ 0 ].has_rope && file.entries[ 0 ].support.empty()
            && std::abs( file.entries[ 0 ].at[ 2 ] - 170.247 ) < 1e-9 && std::abs( file.entries[ 0 ].attach[ 0 ] + 2.013 ) < 1e-9 && file.entries[ 0 ].card == 1113
            && file.entries[ 1 ].has_rope && std::abs( file.entries[ 1 ].rope[ 1 ] - 7.5 ) < 1e-9 && file.entries[ 1 ].range_max == 800 };
        std::printf( "wpisy z punktami: wpisow %zu (maja byc 2), komunikatow %zu (3)  %s\n", file.entries.size(), errors.size(), good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } }
        failed = failed || !good;
    }
    {
        { std::ofstream out { "tests/catenary/supports_test.txt" };
          out << "// rejestr testowy\nsupport Siec_Trakcyjna\\Slupy\\1611-3.t3d {\n  type: mast\n  height: 8.2   // m\n  width_base: 0.385\n  width_top: 0.160\n}\n"
                 "support zly.t3d {\n  type: mast\n  height: x\n}\nsupport niedomkniety.t3d {\n  type: mast\n"; }
        catenary::support_registry registry; std::vector<std::string> errors;
        auto const loaded { registry.load( "tests/catenary/supports_test.txt", errors ) };
        auto const *data { registry.find( "siec_trakcyjna/slupy/1611-3.t3d" ) };
        std::vector<std::string> none;
        auto const good { loaded && registry.size() == 1 && data != nullptr && data->type == "mast" && errors.size() == 3
            && std::abs( data->half_width( 0.0 ) - 0.1925 ) < 1e-9 && std::abs( data->half_width( 8.2 ) - 0.08 ) < 1e-9 && std::abs( data->half_width( 4.1 ) - 0.13625 ) < 1e-9
            && registry.find( "inny.t3d" ) == nullptr && false == catenary::support_registry().load( "tests/catenary/nie_ma.txt", none ) };
        std::printf( "rejestr konstrukcji: wpisow %zu, komunikatow %zu, polowa szerokosci na 4,1 m %.4f m  %s\n", registry.size(), errors.size(), data ? data->half_width( 4.1 ) : -1.0, good ? "OK" : "BLAD" );
        failed = failed || !good;
    }
    {
        // kotwienie i łańcuch z kotwieniami: odczyt, zapis i odczyt zapisanego
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "node 1000 0 k1 anchor device 0461 network C120-2C pole 1611-11 10 0 20 toward 10 5.6 60 distance 650 color szary top_color zolty missing 3 rope_height 7.85 insulators messenger guide old endanchor "
            "node 1000 0 k2 anchor device 0461 pole 1611-11 10 0 endanchor "    // za malo liczb, brak toward
            "node 1000 0 a suspension scheme 1113 1 at 0 5.6 0 attach -2 0 0 endsuspension node 1000 0 b suspension scheme 1113 1 at 0 5.6 60 attach -2 0 60 endsuspension "
            "node 1000 0 r1 suspension scheme 1113 1 at 0 5.6 30.6 pole 1701 -2.6 0 30 umbrella rz spread -2.6 0 30.594 endsuspension "
            "node 1000 0 l1 chain power z voltage 3000 current 4500 resistivity 0.01 material cu thickness 3 state 0 anchor_end k1 middle b middle_device 0408 middle_height 6.5 0 messenger_from a b suspensions a b endchain"
            ), "kotwy.scm", file, errors );
        auto good { file.anchors.size() == 1 && errors.size() >= 1 && file.chains.size() == 1 && file.chains[ 0 ].anchor_end == "k1"
            && file.chains[ 0 ].suspensions.size() == 2 && file.anchors[ 0 ].missing == 3 && file.anchors[ 0 ].top_color == "zolty" && file.anchors[ 0 ].insulators == "messenger" && file.anchors[ 0 ].old_guide && file.anchors[ 0 ].rope_height == 7.85
            && std::abs( file.anchors[ 0 ].toward[ 2 ] - 60.0 ) < 1e-9 && std::abs( file.anchors[ 0 ].distance - 650.0 ) < 1e-9 };
        if( good ) {
            catenary::suspension_file again; std::vector<std::string> none;
            catenary::parse_suspensions( words( catenary::write_suspension( file.entries[ 0 ] ) + " " + catenary::write_suspension( file.entries[ 1 ] ) + " " + catenary::write_anchor( file.anchors[ 0 ] ) + " " + catenary::write_chain( file.chains[ 0 ] ) ), "zapis.scm", again, none );
            for( auto const &e : none ) { std::printf( "  %s\n", e.c_str() ); }
            good = none.empty() && again.anchors.size() == 1 && again.anchors[ 0 ].network == "C120-2C" && again.anchors[ 0 ].pole_type == "1611-11"
                && again.anchors[ 0 ].missing == 3 && again.anchors[ 0 ].insulators == "messenger" && again.anchors[ 0 ].old_guide && again.anchors[ 0 ].rope_height == 7.85 && again.chains.size() == 1 && again.chains[ 0 ].anchor_end == "k1" && again.chains[ 0 ].middle == "b" && again.chains[ 0 ].middle_device == "0408" && again.chains[ 0 ].middle_heights[ 0 ] == 6.5 && again.chains[ 0 ].middle_heights[ 1 ] == 0.0
                && again.chains[ 0 ].messenger_from.size() == 1 && again.chains[ 0 ].messenger_from[ 0 ].second == "b";
            catenary::suspension_file spreadfile; std::vector<std::string> spreaderrors;
            catenary::parse_suspensions( words( catenary::write_suspension( file.entries[ 2 ] ) ), "rozstaw.scm", spreadfile, spreaderrors );
            good = good && file.entries.size() == 3 && file.entries[ 2 ].has_spread && spreaderrors.empty() && spreadfile.entries.size() == 1
                && spreadfile.entries[ 0 ].has_spread && std::abs( spreadfile.entries[ 0 ].spread[ 2 ] - 30.594 ) < 1e-9 && spreadfile.entries[ 0 ].umbrella == "rz";
        }
        std::printf( "kotwienie: wpisow %zu, komunikatow %zu, zapis i odczyt  %s\n", file.anchors.size(), errors.size(), good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } }
        failed = failed || !good;
    }
    {
        // przęsło izolowane z odległością izolatorów od słupa krzyżowego (2026-11-22): "isolated end at <m>", bez "at" - domyślna
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "node 1000 0 a suspension scheme 1113 1 at 0 5.6 0 attach -2 0 0 endsuspension node 1000 0 b suspension scheme 1113 1 at 0 5.6 60 attach -2 0 60 endsuspension "
            "node 1000 0 l1 chain power z isolated start isolated end at 3.25 suspensions a b endchain" ), "izol.scm", file, errors );
        auto good { errors.empty() && file.chains.size() == 1 && file.chains[ 0 ].isolated[ 0 ] && file.chains[ 0 ].isolated[ 1 ]
            && file.chains[ 0 ].isolated_at[ 0 ] < 0.0 && std::abs( file.chains[ 0 ].isolated_at[ 1 ] - 3.25 ) < 1e-9 };
        auto const written { good ? catenary::write_chain( file.chains[ 0 ] ) : std::string() };
        catenary::suspension_file again; std::vector<std::string> none;
        if( good ) {
            catenary::parse_suspensions( words( catenary::write_suspension( file.entries[ 0 ] ) + " " + catenary::write_suspension( file.entries[ 1 ] ) + " " + written ), "izol2.scm", again, none );
            good = none.empty() && again.chains.size() == 1 && written.find( " isolated start isolated end at 3.25" ) != std::string::npos
                && again.chains[ 0 ].isolated_at[ 0 ] < 0.0 && std::abs( again.chains[ 0 ].isolated_at[ 1 ] - 3.25 ) < 1e-9;
        }
        std::printf( "przeslo izolowane: odleglosc izolatorow, zapis i odczyt  %s\n", good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } }
        failed = failed || !good;
    }
    {
        // połączenie 0642/0648 z innym łańcuchem (2026-11-22): "connection <podwieszenie> <karta> <łańcuch> [at <m>]"
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "node 1000 0 a suspension scheme 1113 1 at 0 5.6 0 attach -2 0 0 endsuspension node 1000 0 b suspension scheme 1113 1 at 0 5.6 60 attach -2 0 60 endsuspension "
            "node 1000 0 l1 chain power z connection a 0648 l2 at 2.4 connection b 0642 l3 suspensions a b endchain" ), "pol.scm", file, errors );
        auto good { errors.empty() && file.chains.size() == 1 && file.chains[ 0 ].connections.size() == 2
            && file.chains[ 0 ].connections[ 0 ].card == "0648" && file.chains[ 0 ].connections[ 0 ].other == "l2" && std::abs( file.chains[ 0 ].connections[ 0 ].at - 2.4 ) < 1e-9
            && file.chains[ 0 ].connections[ 1 ].card == "0642" && file.chains[ 0 ].connections[ 1 ].at < 0.0 };
        auto const written { good ? catenary::write_chain( file.chains[ 0 ] ) : std::string() };
        catenary::suspension_file again; std::vector<std::string> none;
        if( good ) {
            catenary::parse_suspensions( words( catenary::write_suspension( file.entries[ 0 ] ) + " " + catenary::write_suspension( file.entries[ 1 ] ) + " " + written ), "pol2.scm", again, none );
            good = none.empty() && again.chains.size() == 1 && written.find( " connection a 0648 l2 at 2.4 connection b 0642 l3" ) != std::string::npos
                && again.chains[ 0 ].connections.size() == 2;
        }
        // zła karta - komunikat
        catenary::suspension_file bad; std::vector<std::string> badnews;
        catenary::parse_suspensions( words(
            "node 1000 0 a suspension scheme 1113 1 at 0 5.6 0 attach -2 0 0 endsuspension node 1000 0 b suspension scheme 1113 1 at 0 5.6 60 attach -2 0 60 endsuspension "
            "node 1000 0 l1 chain power z connection a 0640 l2 suspensions a b endchain" ), "pol3.scm", bad, badnews );
        good = good && false == badnews.empty();
        std::printf( "polaczenia 0642/0648: zapis i odczyt, zla karta  %s\n", good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } }
        failed = failed || !good;
    }
    {
        // podstacja i kabina nowej sieci (2026-11-30): odpływy z odłącznikiem, nastawą, współpracującym; zapis i odczyt
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "node -1 0 pt1 substation at 10 0 20 voltage 3350 internal 0.15 recuperation outlet 10 disconnector od1 partner ks1.10 outlet 20 trip 2800 reclose 2 repeat 2 lockout 30 endsubstation "
            "node -1 0 ks1 substation cabin at 9000 0 20 outlet 10 endsubstation" ), "pt.scm", file, errors );
        auto good { errors.empty() && file.substations.size() == 2 && file.substations[ 0 ].outlets.size() == 2 && file.substations[ 0 ].recuperation
            && file.substations[ 0 ].outlets[ 0 ].disconnector == "od1" && file.substations[ 0 ].outlets[ 0 ].partner == "ks1.10"
            && file.substations[ 0 ].outlets[ 1 ].trip == 2800.0 && file.substations[ 0 ].outlets[ 1 ].repeat == 2 && file.substations[ 1 ].cabin
            && catenary::outlet_trip( file.substations[ 1 ], file.substations[ 1 ].outlets[ 0 ] ) == 2400.0
            && catenary::outlet_trip( file.substations[ 0 ], file.substations[ 0 ].outlets[ 0 ] ) == 3000.0 };
        std::string written;
        for( auto const &station : file.substations ) { written += catenary::write_substation( station ) + " "; }
        catenary::suspension_file again; std::vector<std::string> none;
        catenary::parse_suspensions( words( written ), "pt2.scm", again, none );
        good = good && none.empty() && again.substations.size() == 2 && catenary::write_substation( again.substations[ 0 ] ) == catenary::write_substation( file.substations[ 0 ] );
        catenary::suspension_file bad; std::vector<std::string> badnews;
        catenary::parse_suspensions( words( "node -1 0 pt9 substation outlet 10 endsubstation" ), "pt3.scm", bad, badnews );
        good = good && false == badnews.empty() && bad.substations.empty();
        // daleko od zera scenerii miejsce co do milimetra, jak przy innych wpisach
        catenary::suspension_file distant; std::vector<std::string> distantnews;
        catenary::parse_suspensions( words( "node -1 0 pt8 substation at -12374.634 -4.125 103909.718 outlet 10 endsubstation" ), "pt4.scm", distant, distantnews );
        good = good && distantnews.empty() && distant.substations.size() == 1
            && catenary::write_substation( distant.substations[ 0 ] ).find( " at -12374.634 -4.125 103909.718 " ) != std::string::npos;
        std::printf( "podstacje i kabiny: zapis i odczyt, nastawy domyslne, brak miejsca  %s\n", good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } std::printf( "  %s\n", written.c_str() ); }
        failed = failed || !good;
    }
    {
        // wskaźnik We na wysięgniku (2026-11-30, karta 13-2100): nazwa, wariant tekstury, strona; zapis i odczyt, błędne wpisy
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "node 1000 0 s1 suspension support slup_1 contact p1 sign we9b 3 back endsuspension "
            "node 1000 0 s2 suspension support slup_2 contact p1 sign we4a above endsuspension "
            "node 1000 0 s3 suspension support slup_3 contact p1 endsuspension" ), "we.scm", file, errors );
        auto good { errors.empty() && file.entries.size() == 3 && file.entries[ 0 ].sign == "we9b" && file.entries[ 0 ].sign_skin == 3 && file.entries[ 0 ].sign_back
            && file.entries[ 1 ].sign == "we4a" && file.entries[ 1 ].sign_skin == 1 && false == file.entries[ 1 ].sign_back && file.entries[ 1 ].sign_above && false == file.entries[ 0 ].sign_above
            && catenary::write_suspension( file.entries[ 1 ] ).find( " sign we4a above" ) != std::string::npos && file.entries[ 2 ].sign.empty()
            && catenary::write_suspension( file.entries[ 2 ] ).find( "sign" ) == std::string::npos };
        std::string written;
        for( auto const &entry : file.entries ) { written += catenary::write_suspension( entry ) + " "; }
        catenary::suspension_file again; std::vector<std::string> none;
        catenary::parse_suspensions( words( written ), "we2.scm", again, none );
        good = good && none.empty() && again.entries.size() == 3 && catenary::write_suspension( again.entries[ 0 ] ) == catenary::write_suspension( file.entries[ 0 ] )
            && catenary::write_suspension( again.entries[ 1 ] ) == catenary::write_suspension( file.entries[ 1 ] );
        for( auto const *text : { "sign we7", "sign we4a 2", "sign we9a 4", "sign", "sign we1 back 1" } ) {
            catenary::suspension_file bad; std::vector<std::string> badnews;
            catenary::parse_suspensions( words( std::string( "node 1000 0 s9 suspension support slup_9 contact p1 " ) + text + " endsuspension" ), "we3.scm", bad, badnews );
            good = good && false == badnews.empty();
        }
        std::printf( "wskazniki We: zapis i odczyt, warianty tekstury, bledne wpisy  %s\n", good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } std::printf( "  %s\n", written.c_str() ); }
        failed = failed || !good;
    }
    {
        // odciągi słupów do ziemi i wysokość słupa (2026-12-01): podwieszenie i kotwienie, zapis i odczyt, wpis bez nich bez zmian, błędne
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "node 1000 0 s1 suspension support slup_1 contact p1 pole_lift -0.75 guy 370 8.1 0.2 35 1 2 guy 190 5.4 0 22 0 0 endsuspension "
            "node 1000 0 s2 suspension support slup_2 contact p1 endsuspension "
            "node 1000 0 k1 anchor device 0461 pole 1611-12 1 2 3 toward 50 2 3 pole_lift 0.5 guy 180 8.1 0 35 0 0 endanchor" ), "guy.scm", file, errors );
        auto const &s1 { file.entries.empty() ? catenary::suspension() : file.entries[ 0 ] };
        auto good { errors.empty() && file.entries.size() == 2 && file.anchors.size() == 1 && s1.pole_lift == -0.75 && s1.guys.size() == 2
            && std::abs( s1.guys[ 0 ].heading - 10.0 ) < 1e-9 && s1.guys[ 0 ].distance == 8.1 && s1.guys[ 0 ].height == 0.2 && s1.guys[ 0 ].load == 35
            && s1.guys[ 0 ].insulated && s1.guys[ 0 ].point == 2 && s1.guys[ 1 ].load == 22 && false == s1.guys[ 1 ].insulated
            && file.anchors[ 0 ].pole_lift == 0.5 && file.anchors[ 0 ].guys.size() == 1 && file.anchors[ 0 ].guys[ 0 ].heading == 180.0
            && catenary::write_suspension( file.entries[ 1 ] ).find( "guy" ) == std::string::npos
            && catenary::write_suspension( file.entries[ 1 ] ).find( "pole_lift" ) == std::string::npos };
        std::string written;
        for( auto const &entry : file.entries ) { written += catenary::write_suspension( entry ) + " "; }
        written += catenary::write_anchor( file.anchors[ 0 ] );
        catenary::suspension_file again; std::vector<std::string> none;
        catenary::parse_suspensions( words( written ), "guy2.scm", again, none );
        good = good && none.empty() && again.entries.size() == 2 && again.anchors.size() == 1
            && catenary::write_suspension( again.entries[ 0 ] ) == catenary::write_suspension( file.entries[ 0 ] )
            && catenary::write_anchor( again.anchors[ 0 ] ) == catenary::write_anchor( file.anchors[ 0 ] );
        for( auto const *text : { "guy 10 8.1 0 30 0 0", "guy 10 8.1 0 35 2 0", "guy 10 1 0 35 0 0", "guy 10 8.1 0 35 0 5", "guy 10 8.1 0 35 0",
                                  "pole_lift 4", "guy 1 8 0 35 0 0 guy 2 8 0 35 0 0 guy 3 8 0 35 0 0 guy 4 8 0 35 0 0 guy 5 8 0 35 0 0" } ) {
            catenary::suspension_file bad; std::vector<std::string> badnews;
            catenary::parse_suspensions( words( std::string( "node 1000 0 s9 suspension support slup_9 contact p1 " ) + text + " endsuspension" ), "guy3.scm", bad, badnews );
            good = good && false == badnews.empty();
        }
        std::printf( "odciagi slupow i pole_lift: zapis i odczyt, bez wpisu bez zmian, bledne wpisy  %s\n", good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } std::printf( "  %s\n", written.c_str() ); }
        failed = failed || !good;
    }
    {
        // fundament wylewany: wykonanie i tekstura (2026-12-02) w podwieszeniu i kotwieniu; tekstura izolatora sekcyjnego w łańcuchu
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "node 1000 0 s1 suspension support slup_1 contact p1 foundation 2 3 foundation_lift -0.35 endsuspension "
            "node 1000 0 s2 suspension support slup_2 contact p1 endsuspension "
            "node 1000 0 k1 anchor device 0461 pole 1701-01 1 2 3 toward 50 2 3 foundation 4 0 foundation_lift 0.2 safety up endanchor "
            "node 1000 0 c1 chain power z1 insulator s1 resin - at 12.5 skin siec_trakcyjna/siec_new insulator s2 ceramic - "
            "suspensions s1 s2 endchain" ), "fund.scm", file, errors );
        auto good { errors.empty() && file.entries.size() == 2 && file.anchors.size() == 1 && file.chains.size() == 1
            && file.entries[ 0 ].foundation_variant == 2 && file.entries[ 0 ].foundation_skin == 3 && file.entries[ 1 ].foundation_variant == 0
            && file.anchors[ 0 ].foundation_variant == 4 && file.anchors[ 0 ].foundation_skin == 0
            && file.entries[ 0 ].foundation_lift == -0.35 && file.entries[ 1 ].foundation_lift == 0.0 && file.anchors[ 0 ].foundation_lift == 0.2 && file.anchors[ 0 ].safety_up
            && catenary::write_suspension( file.entries[ 1 ] ).find( "foundation" ) == std::string::npos
            && file.chains[ 0 ].insulators.size() == 2 && file.chains[ 0 ].insulators[ 0 ].skin == "siec_trakcyjna/siec_new"
            && file.chains[ 0 ].insulators[ 0 ].at == 12.5 && file.chains[ 0 ].insulators[ 1 ].skin.empty() };
        std::string written;
        for( auto const &entry : file.entries ) { written += catenary::write_suspension( entry ) + " "; }
        if( file.anchors.size() == 1 && file.chains.size() == 1 ) { written += catenary::write_anchor( file.anchors[ 0 ] ) + " " + catenary::write_chain( file.chains[ 0 ] ); }
        catenary::suspension_file again; std::vector<std::string> none;
        catenary::parse_suspensions( words( written ), "fund2.scm", again, none );
        good = good && none.empty() && again.entries.size() == 2 && again.anchors.size() == 1 && again.chains.size() == 1 && file.entries.size() == 2
            && catenary::write_suspension( again.entries[ 0 ] ) == catenary::write_suspension( file.entries[ 0 ] )
            && catenary::write_anchor( again.anchors[ 0 ] ) == catenary::write_anchor( file.anchors[ 0 ] )
            && catenary::write_chain( again.chains[ 0 ] ) == catenary::write_chain( file.chains[ 0 ] );
        for( auto const *text : { "foundation 5 0", "foundation 1", "foundation 1.5 2", "foundation -1 0", "foundation_lift 3.5", "foundation_lift" } ) {
            catenary::suspension_file bad; std::vector<std::string> badnews;
            catenary::parse_suspensions( words( std::string( "node 1000 0 s9 suspension support slup_9 contact p1 " ) + text + " endsuspension" ), "fund3.scm", bad, badnews );
            good = good && false == badnews.empty();
        }
        std::printf( "fundament wylewany (wykonanie, tekstura) i tekstura izolatora sekcyjnego: zapis i odczyt, bledne wpisy  %s\n", good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } std::printf( "  %s\n", written.c_str() ); }
        failed = failed || !good;
    }
    {
        // odciągi nóg bramki (2026-12-03) i grunt pod liną kotwienia środkowego (middle_ground)
        catenary::suspension_file file; std::vector<std::string> errors;
        catenary::parse_suspensions( words(
            "node 1000 0 b1 gantry beam E101 level low side 1 mast M1 0 0 0 mast M1 10 0 0 guy 1 180 8.1 0 35 0 0 guy 2 0 5.4 -0.5 22 1 0 guy 2 90 8.1 0 35 0 0 endgantry "
            "node 1000 0 b2 gantry beam E101 level low side 1 mast M1 0 0 20 mast M1 10 0 20 endgantry "
            "node 1000 0 s1 suspension support slup_1 contact p1 endsuspension node 1000 0 s2 suspension support slup_2 contact p1 endsuspension "
            "node 1000 0 s3 suspension support slup_3 contact p1 endsuspension "
            "node 1000 0 c1 chain power z1 middle s2 middle_ground 3 -0.4 -1.25 -0.8 2 0.3 0.1 suspensions s1 s2 s3 endchain" ), "guys.scm", file, errors );
        auto good { errors.empty() && file.gantries.size() == 2 && file.chains.size() == 1
            && file.gantries[ 0 ].guys[ 0 ].size() == 1 && file.gantries[ 0 ].guys[ 1 ].size() == 2 && file.gantries[ 0 ].guys[ 1 ][ 0 ].load == 22
            && file.gantries[ 0 ].guys[ 1 ][ 0 ].insulated && file.gantries[ 1 ].guys[ 0 ].empty() && file.gantries[ 1 ].guys[ 1 ].empty()
            && catenary::write_gantry( file.gantries[ 1 ] ).find( "guy" ) == std::string::npos
            && file.chains[ 0 ].middle_ground[ 0 ].size() == 3 && file.chains[ 0 ].middle_ground[ 0 ][ 1 ] == -1.25 && file.chains[ 0 ].middle_ground[ 1 ].size() == 2 && file.chains[ 0 ].middle_ground[ 1 ][ 0 ] == 0.3 };
        std::string written;
        for( auto const &gantry : file.gantries ) { written += catenary::write_gantry( gantry ) + " "; }
        for( auto const &entry : file.entries ) { written += catenary::write_suspension( entry ) + " "; }
        if( file.chains.size() == 1 ) { written += catenary::write_chain( file.chains[ 0 ] ); }
        catenary::suspension_file again; std::vector<std::string> none;
        catenary::parse_suspensions( words( written ), "guys2.scm", again, none );
        good = good && none.empty() && again.gantries.size() == 2 && again.chains.size() == 1 && file.chains.size() == 1
            && catenary::write_gantry( again.gantries[ 0 ] ) == catenary::write_gantry( file.gantries[ 0 ] )
            && catenary::write_chain( again.chains[ 0 ] ) == catenary::write_chain( file.chains[ 0 ] );
        // łańcuch bez wpisu: bez middle_ground w zapisie
        catenary::suspension_file plain; std::vector<std::string> quiet;
        catenary::parse_suspensions( words( "node 1000 0 s1 suspension support slup_1 contact p1 endsuspension node 1000 0 s2 suspension support slup_2 contact p1 endsuspension "
            "node 1000 0 s3 suspension support slup_3 contact p1 endsuspension node 1000 0 c2 chain power z1 middle s2 suspensions s1 s2 s3 endchain" ), "guys3.scm", plain, quiet );
        good = good && quiet.empty() && plain.chains.size() == 1 && plain.chains[ 0 ].middle_ground[ 0 ].empty() && plain.chains[ 0 ].middle_ground[ 1 ].empty()
            && catenary::write_chain( plain.chains[ 0 ] ).find( "middle_ground" ) == std::string::npos;
        for( auto const *text : { "guy 3 0 8.1 0 35 0 0", "guy 1 0 8.1 0 30 0 0", "guy 1 0 8.1", "guy 1 0 8.1 0 35 0 0 guy 1 0 8.1 0 35 0 0 guy 1 0 8.1 0 35 0 0 guy 1 0 8.1 0 35 0 0 guy 1 0 8.1 0 35 0 0" } ) {
            catenary::suspension_file bad; std::vector<std::string> badnews;
            catenary::parse_suspensions( words( std::string( "node 1000 0 b9 gantry beam E101 mast M1 0 0 0 mast M1 10 0 0 " ) + text + " endgantry" ), "guys4.scm", bad, badnews );
            good = good && false == badnews.empty();
        }
        {
            catenary::suspension_file bad; std::vector<std::string> badnews;
            catenary::parse_suspensions( words( "node 1000 0 s1 suspension support slup_1 contact p1 endsuspension node 1000 0 s2 suspension support slup_2 contact p1 endsuspension "
                "node 1000 0 s3 suspension support slup_3 contact p1 endsuspension node 1000 0 c9 chain power z1 middle s2 middle_ground 2 0 12 0 suspensions s1 s2 s3 endchain" ), "guys5.scm", bad, badnews );
            good = good && false == badnews.empty();
        }
        std::printf( "odciagi nog bramki i grunt pod lina kotwienia srodkowego: zapis i odczyt, bez wpisu bez zmian, bledne wpisy  %s\n", good ? "OK" : "BLAD" );
        if( false == good ) { for( auto const &e : errors ) { std::printf( "  %s\n", e.c_str() ); } std::printf( "  %s\n", written.c_str() ); }
        failed = failed || !good;
    }
    return failed ? 1 : 0;
}
