#pragma once

// Wóda w kabinie (Jan 2026-12-18, "jak w My Summer Car"): butelka i kieliszek maszynisty, nalewanie i picie z klawiszy, promile we
// krwi liczone z wypitego alkoholu (wchłanianie z żołądka, spalanie), a z promili skutki: bujanie i rozmycie obrazu, opóźnione
// sterowanie, czkawka. Wszystko za przełącznikiem "vices" w eu07.ini (domyślnie wyłączone). Stan jest tego gracza: nic nie idzie
// do sieci, a polecenia pojazdu opóźnione przez promile idą dalej zwykłą drogą

namespace vices {

// przyjęte wartości (ZAŁOŻENIA, do podmiany na ustawienia, gdy będzie po co): wódka 40%, kieliszek 50 ml, butelka 0,5 l,
// maszynista 80 kg, współczynnik Widmarka 0,7, spalanie 0,15 promila na godzinę, połowa wypitego wchłania się w 15 minut
inline constexpr double kStrength { 0.40 };
inline constexpr double kShotMl { 50.0 };
inline constexpr double kBottleMl { 500.0 };
inline constexpr double kEthanolDensity { 0.789 };   // g/ml
inline constexpr double kBodyMassKg { 80.0 };
inline constexpr double kWidmark { 0.7 };
inline constexpr double kEliminationPerHour { 0.15 }; // promila
inline constexpr double kAbsorptionHalfLife { 15.0 * 60.0 }; // s

// alkohol w ciele maszynisty: w żołądku (jeszcze nie działa) i we krwi (promile). Czas symulacji w sekundach
class alcohol {
public:
    // wypity kieliszek albo inna porcja: Ml mililitrów wódki
    void drink( double Ml );
    // upływ Seconds sekund: wchłanianie z żołądka do krwi i spalanie
    void update( double Seconds );
    // stężenie we krwi w promilach
    double promille() const;
    // jeszcze w żołądku, w gramach etanolu
    double stomach() const { return m_stomach; }
    void reset() { m_stomach = 0.0; m_blood = 0.0; }

private:
    double m_stomach { 0.0 }; // g etanolu
    double m_blood { 0.0 };   // g etanolu rozprowadzonego w ciele
};

// skutki promili: wszystko zero przy 0, rośnie do około 3 promili, dalej już nie
struct effects {
    double roll { 0.0 };   // przechył kamery, radiany
    double pitch { 0.0 };  // kiwanie kamery, radiany
    double blur { 1.0 };   // mnożnik czasu migawki rozmycia ruchu
    double delay { 0.0 };  // opóźnienie poleceń pojazdu, sekundy (bez rozrzutu)
};
// skutki Promille promili w chwili Time (sekundy czasu rzeczywistego; bujanie to suma wolnych sinusów)
effects effects_at( double Promille, double Time );
// opóźnienie jednego polecenia: delay z effects_at i rozrzut do połowy tego, z Random w [0, 1)
double command_delay( double Promille, double Random );
// szansa czkawki na sekundę przy Promille promilach (od 0,5 promila w górę)
double hiccup_rate( double Promille );

// butelka i kieliszek
class bottle {
public:
    // nalewa kieliszek z butelki; false: kieliszek już pełny albo butelka pusta
    bool pour();
    // wypija kieliszek; zwraca wypite ml (0: kieliszek pusty)
    double drink();
    bool glass_full() const { return m_glass > 0.0; }
    double left() const { return m_bottle; }
    // nowa butelka
    void refill() { m_bottle = kBottleMl; }

private:
    double m_bottle { kBottleMl };
    double m_glass { 0.0 };
};

} // namespace vices
