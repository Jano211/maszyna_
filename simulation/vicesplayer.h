#pragma once

// wóda maszynisty w grze (simulation/vices.h): butelka, kieliszek i promile tego gracza, dźwięki, czkawka i polecenia pojazdu
// opóźnione przez promile. Tylko z "vices yes" w eu07.ini; wyłączone - nic się nie zmienia

#include "input/command.h"
#include "simulation/vices.h"

#include <cstdint>
#include <deque>
#include <memory>
#include <random>

class sound_source;

namespace vices {

// the entity the commands of the vodka go to (command_relay::post()), next to the camera (entity 0)
inline constexpr std::uint32_t kRecipient { static_cast<std::uint32_t>( command_target::entity ) | 1u };

class player {
public:
    player();
    ~player();
    player( player const & ) = delete;
    player &operator=( player const & ) = delete;

    // ten jeden gracz tej gry
    static player &get();
    // wóda włączona (vices w eu07.ini)
    static bool enabled();

    // polecenie wódy (vodkapour, vodkadrink); false: nie wódy
    bool on_command( command_data const &Command );
    // polecenie pojazdu zatrzymane na czas opóźnienia przez promile; false: idzie od razu
    bool hold( command_data const &Command, std::uint32_t Recipient );
    // krok: Seconds sekund czasu symulacji (ciało), Realtime - czas rzeczywisty teraz (bujanie, opóźnione polecenia)
    void update( double Seconds, double Realtime );
    // skutki teraz
    effects now() const { return m_effects; }
    double promille() const { return m_body.promille(); }

private:
    struct delayed_command {
        command_data data;
        std::uint32_t recipient { 0 };
        double release { 0.0 };
    };
    void play( std::unique_ptr<sound_source> &Sound, char const *File );

    bottle m_bottle;
    alcohol m_body;
    effects m_effects;
    std::deque<delayed_command> m_delayed;
    double m_realtime { 0.0 };
    std::mt19937 m_random { 2137u };
    std::unique_ptr<sound_source> m_pour;
    std::unique_ptr<sound_source> m_gulp;
    std::unique_ptr<sound_source> m_hiccup;
};

} // namespace vices
