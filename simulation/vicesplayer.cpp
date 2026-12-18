#include "stdafx.h"
#include "simulation/vicesplayer.h"

#include "audio/sound.h"
#include "application/uitranscripts.h"
#include "simulation/simulation.h"
#include "utilities/Globals.h"
#include "utilities/Logs.h"
#include "utilities/Timer.h"
#include "utilities/translation.h"
#include "utilities/utilities.h"

#include <format>

namespace vices {

namespace {

// dźwięki w danych gry (ZAŁOŻENIE, do dorobienia w SVN; bez nich cisza): sounds/vices/
constexpr char const *kPourSound { "vices/nalewanie.wav" };
constexpr char const *kGulpSound { "vices/lyk.wav" };
constexpr char const *kHiccupSound { "vices/czkawka.wav" };

void tell( std::string const &Text ) {
    ui::Transcripts.AddLine( Text, 0.0, 4.0, false );
}

} // namespace

player::player() = default;
player::~player() = default;

player &player::get() {
    static player one;
    return one;
}

bool player::enabled() {
    return Global.vices;
}

void player::play( std::unique_ptr<sound_source> &Sound, char const *File ) {
    if( Sound == nullptr ) {
        // tylko gdy plik jest: bez niego bez błędów w logu
        if( false == FileExists( std::string( paths::sounds ) + File ) ) { return; }
        Sound = std::make_unique<sound_source>( sound_placement::general );
        Sound->deserialize( std::string { File }, sound_type::single );
    }
    if( false == Sound->empty() ) { Sound->play(); }
}

bool player::on_command( command_data const &Command ) {
    if( Command.command != user_command::vodkapour && Command.command != user_command::vodkadrink ) { return false; }
    if( false == enabled() || Command.action == GLFW_RELEASE ) { return true; }
    if( Command.command == user_command::vodkapour ) {
        if( m_bottle.glass_full() ) { tell( STR( "The glass is full already" ) ); }
        else if( false == m_bottle.pour() ) {
            // pusta: następna, kierownik pociągu zawsze ma
            m_bottle.refill();
            tell( STR( "The bottle is empty; a new one from the bag" ) );
        }
        else {
            play( m_pour, kPourSound );
            tell( std::format( "{} ({:.0f} ml)", STR( "Poured" ), m_bottle.left() ) );
        }
        return true;
    }
    auto const drunk { m_bottle.drink() };
    if( drunk <= 0.0 ) {
        tell( STR( "The glass is empty: pour first" ) );
        return true;
    }
    m_body.drink( drunk );
    play( m_gulp, kGulpSound );
    tell( std::format( "{} ({:.2f} ‰)", STR( "Down the hatch" ), m_body.promille() ) );
    return true;
}

bool player::hold( command_data const &Command, std::uint32_t const Recipient ) {
    if( false == enabled() ) { return false; }
    std::uniform_real_distribution<double> random { 0.0, 1.0 };
    auto const delay { command_delay( m_body.promille(), random( m_random ) ) };
    if( delay < 0.02 ) { return false; }
    // nie wcześniej niż poprzednie: naciśnięcie i puszczenie klawisza idą w swojej kolejności
    auto release { m_realtime + delay };
    if( false == m_delayed.empty() ) { release = std::max( release, m_delayed.back().release ); }
    m_delayed.push_back( { Command, Recipient, release } );
    return true;
}

void player::update( double const Seconds, double const Realtime ) {
    m_realtime = Realtime;
    // polecenia wódy (wyłączona: zdjęte z kolejki bez skutku)
    command_data command;
    while( simulation::Commands.pop( command, kRecipient ) ) {
        on_command( command );
    }
    if( false == enabled() ) {
        // wyłączona w trakcie: co czekało, idzie od razu
        for( auto const &delayed : m_delayed ) { simulation::Commands.push( delayed.data, delayed.recipient ); }
        m_delayed.clear();
        m_effects = {};
        Global.gfx_motionblur_scale = 1.0f;
        return;
    }
    m_body.update( Seconds );
    m_effects = effects_at( m_body.promille(), Realtime );
    Global.gfx_motionblur_scale = static_cast<float>( m_effects.blur );
    // czkawka
    if( Seconds > 0.0 ) {
        std::uniform_real_distribution<double> random { 0.0, 1.0 };
        if( random( m_random ) < hiccup_rate( m_body.promille() ) * Seconds ) {
            play( m_hiccup, kHiccupSound );
            tell( STR( "*hic*" ) );
        }
    }
    // opóźnione polecenia, których czas przyszedł
    while( false == m_delayed.empty() && m_delayed.front().release <= Realtime ) {
        simulation::Commands.push( m_delayed.front().data, m_delayed.front().recipient );
        m_delayed.pop_front();
    }
}

} // namespace vices
