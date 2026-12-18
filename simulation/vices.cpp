#include "stdafx.h"
#include "simulation/vices.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace vices {

namespace {

// gramy etanolu na promil we krwi (Widmark): masa ciała razy współczynnik
constexpr double kGramsPerPromille { kBodyMassKg * kWidmark };
// skutki przestają rosnąć przy tylu promilach
constexpr double kPromilleFull { 3.0 };
// największe bujanie (przy kPromilleFull): przechył i kiwanie w radianach
constexpr double kRollMax { 0.10 };
constexpr double kPitchMax { 0.05 };
// rozmycie ruchu: migawka najwyżej tyle razy dłuższa
constexpr double kBlurMax { 12.0 };
// opóźnienie poleceń: najwyżej tyle sekund (bez rozrzutu)
constexpr double kDelayMax { 0.9 };

double share( double const Promille ) {
    return std::clamp( Promille / kPromilleFull, 0.0, 1.0 );
}

} // namespace

void alcohol::drink( double const Ml ) {
    if( Ml <= 0.0 ) { return; }
    m_stomach += Ml * kStrength * kEthanolDensity;
}

void alcohol::update( double const Seconds ) {
    if( Seconds <= 0.0 ) { return; }
    // wchłanianie pierwszego rzędu: połowa w kAbsorptionHalfLife
    auto const absorbed { m_stomach * ( 1.0 - std::exp2( -Seconds / kAbsorptionHalfLife ) ) };
    m_stomach -= absorbed;
    m_blood += absorbed;
    // spalanie stałe w czasie (zerowego rzędu)
    m_blood = std::max( 0.0, m_blood - kEliminationPerHour * kGramsPerPromille * Seconds / 3600.0 );
}

double alcohol::promille() const {
    return m_blood / kGramsPerPromille;
}

effects effects_at( double const Promille, double const Time ) {
    auto const level { share( Promille ) };
    effects result;
    // wolne, niezgrane ze sobą sinusy: bujanie nie powtarza się w oczywisty sposób
    auto const tau { 2.0 * std::numbers::pi };
    result.roll = kRollMax * level * ( 0.6 * std::sin( tau * Time / 7.3 ) + 0.4 * std::sin( tau * Time / 3.1 + 1.7 ) );
    result.pitch = kPitchMax * level * ( 0.7 * std::sin( tau * Time / 5.9 + 0.4 ) + 0.3 * std::sin( tau * Time / 2.3 + 2.9 ) );
    result.blur = 1.0 + ( kBlurMax - 1.0 ) * level;
    result.delay = kDelayMax * level;
    return result;
}

double command_delay( double const Promille, double const Random ) {
    auto const delay { kDelayMax * share( Promille ) };
    return delay * ( 1.0 + 0.5 * std::clamp( Random, 0.0, 1.0 ) );
}

double hiccup_rate( double const Promille ) {
    // od 0,5 promila; przy 3 promilach mniej więcej co pół minuty
    return std::clamp( ( Promille - 0.5 ) / 2.5, 0.0, 1.0 ) / 30.0;
}

bool bottle::pour() {
    if( m_glass > 0.0 || m_bottle <= 0.0 ) { return false; }
    m_glass = std::min( kShotMl, m_bottle );
    m_bottle -= m_glass;
    return true;
}

double bottle::drink() {
    auto const drunk { m_glass };
    m_glass = 0.0;
    return drunk;
}

} // namespace vices
