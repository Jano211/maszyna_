/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/

#include "stdafx.h"
#include "physics/components/dieselmodel.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

namespace
{

constexpr double fuelHeatingValue{42700.0}; // of the diesel fuel, lower [kJ/kg]
constexpr double stoichiometricRatio{14.5}; // of air to diesel fuel [kg/kg]
constexpr double gasConstant{287.0}; // of air [J/(kg K)]
constexpr double atmosphere{1.01325}; // [bar]
constexpr double isentropicExponent{0.286}; // (kappa - 1) / kappa of air
constexpr double zeroCelsius{273.15}; // [K]
constexpr double referenceAmbient{15.0}; // the air the definition's nominal figures are worked out at [°C]
constexpr double oilReference{70.0}; // the oil temperature the papers give the oil pressures and the friction at [°C]
constexpr double turbineCooling{0.85}; // of the absolute temperature of the exhaust left after the turbine, estimated
constexpr double cleanLambda{2.0}; // the exhaust is clear at this air to fuel ratio and over
constexpr double blackLambda{1.2}; // and black at this one and under
// the exhaust is seen clear only from this ratio: an old engine at its nominal power leaves a light haze (estimated)
constexpr double smokeLambda{2.5};
constexpr double cleanBurnShare{0.8}; // of the fuel's heat the pistons get at the stoichiometric ratio, against plentiful air
constexpr double oilDensity{0.89}; // [kg/l]
// what a worn out engine (Wear=1) does against a new one, estimated: it burns this much more of its oil (by the square of the
// wear), loses this share of the work of its pistons with the compression and this share of its oil pressure
constexpr double wornOilBurn{20.0};
constexpr double wornCompression{0.3};
constexpr double wornBearings{0.6};
// the oil the papers give the pressures and the friction for: SAE 30, about 100 cSt at 40 °C and 11 cSt at 100 °C
constexpr double referenceViscosity40{100.0};
constexpr double referenceViscosity100{11.0};
// the oil thermostat lets the engine work again this much under its temperature [K], estimated
constexpr double oilThermostatHysteresis{4.0};
// a cold engine turned by the starter: the compression warms its cylinders by this much a second at the idle revolutions
// [K/s], and they lose the warmth to the cooling water in this time [s], estimated
constexpr double crankingWarmthRate{2.0};
constexpr double crankingWarmthLoss{60.0};

double angular(double const Revolutions)
{
	return 2.0 * std::numbers::pi * Revolutions;
}

// the share of the fuel's heat the pistons get at the air to fuel ratio, against plentiful air: short of air the fuel
// burns late and partly, and with less air than the stoichiometric ratio the rest of the fuel doesn't burn at all
double combustionShare(double const Lambda)
{
	if (Lambda >= cleanLambda)
	{
		return 1.0;
	}
	if (Lambda >= 1.0)
	{
		return std::lerp(cleanBurnShare, 1.0, (Lambda - 1.0) / (cleanLambda - 1.0));
	}
	return cleanBurnShare * std::max(Lambda, 0.0);
}

// the kinematic viscosity [cSt] at the temperature of an oil of the given viscosities at 40 and 100 °C, by the Walther
// equation of ASTM D341: log log (v + 0.7) = A - B log T
double viscosityAt(double const Viscosity40, double const Viscosity100, double const Temperature)
{
	auto const walther{[](double const Viscosity) { return std::log10(std::log10(Viscosity + 0.7)); }};
	auto const t40{std::log10(40.0 + zeroCelsius)};
	auto const t100{std::log10(100.0 + zeroCelsius)};
	auto const slope{(walther(Viscosity40) - walther(Viscosity100)) / (t100 - t40)};
	auto const value{walther(Viscosity40) - slope * (std::log10(Temperature + zeroCelsius) - t40)};
	return std::pow(10.0, std::pow(10.0, value)) - 0.7;
}

} // namespace

namespace physics
{

void DieselModel::Setup()
{
	if (false == IsFitted())
	{
		return;
	}
	auto const cylinder{std::numbers::pi * 0.25 * config.bore * config.bore * config.stroke};
	displacement = config.cylinders * cylinder;
	auto const nominal{config.nominalRevolutions / 60.0};
	nominalFuelFlow = config.fuelConsumption * config.nominalPower / 3.6e6;
	fuelPerRevolution = nominalFuelFlow / nominal;
	nominalFrictionMoment = config.frictionShare * config.nominalPower * 1000.0 / angular(nominal);
	// at the nominal power the turbocharger gives the nominal boost: the moment on the pistons then is the power and the
	// friction, from the fuel burnt at the ratio that boost gives
	auto const charge{ChargeAt(nominal, 1.0, config.boostPressure, referenceAmbient)};
	auto const indicatedPower{config.nominalPower * (1.0 + config.frictionShare)};
	indicatedEfficiency = indicatedPower / (nominalFuelFlow * fuelHeatingValue * combustionShare(charge.lambda));
	nominalLambda = charge.lambda;
	nominalExhaustFlow = ExhaustFlowOf(charge, referenceAmbient);
	Reset();
}

bool DieselModel::SetOilGrade(std::string_view const Grade)
{
	struct OilGrade
	{
		std::string_view name;
		double viscosity40;
		double viscosity100;
	};
	// typical viscosities of the grades of engine oil [cSt]
	static constexpr std::array grades{
	    OilGrade{"SAE30", 100.0, 11.0}, OilGrade{"SAE40", 150.0, 14.5}, OilGrade{"SAE50", 220.0, 19.0}, OilGrade{"0W20", 45.0, 8.3},
	    OilGrade{"5W30", 60.0, 10.5},   OilGrade{"5W40", 85.0, 14.0},   OilGrade{"10W30", 70.0, 10.8}, OilGrade{"10W40", 95.0, 14.5},
	    OilGrade{"10W60", 160.0, 24.0}, OilGrade{"15W40", 110.0, 14.8}, OilGrade{"20W50", 155.0, 18.5}};
	auto const grade{std::ranges::find(grades, Grade, &OilGrade::name)};
	if (grade == grades.end())
	{
		return false;
	}
	config.oilViscosity40 = grade->viscosity40;
	config.oilViscosity100 = grade->viscosity100;
	return true;
}

void DieselModel::Reset()
{
	rack = 0.0;
	rackDemand = 0.0;
	rackLimit = 0.0;
	protectionIndicator = 0.0;
	governorIntegral = 0.0;
	boost = 0.0;
	lambda = 0.0;
	fuelFlow = 0.0;
	shaftPower = 0.0;
	excitation = 0.0;
	soot = 0.0;
	startUnburnt = 0.0;
	exhaustFlow = 0.0;
	oilPressure = 0.0;
	oilVolume = config.oilCapacity;
	oilBurnt = 0.0;
	overspeedTripped = false;
	oilHot = false;
	fires = true;
	running = false;
	runUp = false;
	crankingWarmth = 0.0;
}

double DieselModel::Wear() const
{
	return std::clamp(config.wear, 0.0, 1.0);
}

// the viscosity of the oil of the definition at the temperature, against that of the SAE 30 at 70 °C
double DieselModel::ViscosityRatio(double const OilTemperature) const
{
	return viscosityAt(config.oilViscosity40, config.oilViscosity100, OilTemperature) / viscosityAt(referenceViscosity40, referenceViscosity100, oilReference);
}

double DieselModel::NominalStackTemperature() const
{
	return (config.exhaustTemperature + zeroCelsius) * turbineCooling - zeroCelsius;
}

// the power indicator the boost protection of the governor lets the rack go to at the boost, by its table
double DieselModel::BoostProtectionIndicator(double const Boost) const
{
	auto const &table{config.boostProtection};
	if (Boost >= table.back().first)
	{
		return config.rackZero + config.rackMax * (config.rackNominal - config.rackZero);
	}
	auto indicator{table.front().second};
	if (auto const next{std::ranges::find_if(table, [Boost](auto const &Point) { return Point.first > Boost; })}; next != table.begin())
	{
		auto const &previous{*(next - 1)};
		indicator = std::lerp(previous.second, next->second, (Boost - previous.first) / (next->first - previous.first));
	}
	return indicator;
}

double DieselModel::ChargeAirDensity(double const Boost, double const Ambient) const
{
	auto const ambient{Ambient + zeroCelsius};
	auto const pressure{atmosphere + std::max(Boost, 0.0)};
	// the compressor heats the air it compresses; there's no charge air cooler
	auto const heating{(std::pow(pressure / atmosphere, isentropicExponent) - 1.0) / config.compressorEfficiency};
	return pressure * 1.0e5 / (gasConstant * ambient * (1.0 + heating));
}

DieselModel::Charge DieselModel::ChargeAt(double const Revolutions, double const Rack, double const Boost, double const Ambient) const
{
	Charge charge;
	// four strokes: the cylinders take in their charge every second revolution
	charge.air = config.volumetricEfficiency * ChargeAirDensity(Boost, Ambient) * displacement * Revolutions * 0.5;
	charge.fuel = std::max(Rack, 0.0) * fuelPerRevolution * Revolutions;
	charge.lambda = (charge.fuel > 0.0 ? charge.air / (stoichiometricRatio * charge.fuel) : 99.0);
	return charge;
}

double DieselModel::IndicatedMoment(Charge const &Fuel, double const Revolutions) const
{
	if (Revolutions <= 0.0)
	{
		return 0.0;
	}
	auto const compression{1.0 - wornCompression * Wear()};
	auto const power{Fuel.fuel * fuelHeatingValue * indicatedEfficiency * compression * combustionShare(Fuel.lambda)};
	return power * 1000.0 / angular(Revolutions);
}

// the friction of the pistons, the bearings and the gears, more with thicker oil
double DieselModel::FrictionMoment(double const Revolutions, double const OilTemperature) const
{
	auto const share{0.4 + 0.6 * Revolutions / (config.nominalRevolutions / 60.0)};
	return nominalFrictionMoment * share * std::min(std::pow(ViscosityRatio(OilTemperature), 0.25), 3.0);
}

// the boost the turbocharger runs up to with the exhaust of the step: the exhaust gives the turbine the more energy, the
// more fuel the cylinders burn
double DieselModel::BoostTarget(Charge const &Fuel) const
{
	if (false == config.turbocharger)
	{
		return 0.0;
	}
	// the fuel a cold engine doesn't fire gives the turbine nothing
	return (fires ? config.boostPressure * Fuel.fuel / nominalFuelFlow : 0.0);
}

double DieselModel::ExhaustFlowOf(Charge const &Fuel, double const Ambient) const
{
	if (Fuel.fuel <= 0.0)
	{
		return 0.0;
	}
	// the exhaust is the hotter, the less air there's to the fuel
	auto const heating{(config.exhaustTemperature - referenceAmbient) * std::min(nominalLambda / Fuel.lambda, 3.0)};
	auto const temperature{(Ambient + zeroCelsius + heating) * turbineCooling};
	return (Fuel.air + Fuel.fuel) * gasConstant * temperature / (atmosphere * 1.0e5);
}

// the gear pump driven by the engine gives the more pressure, the faster it turns and the thicker the oil is; short of oil
// it draws air and the pressure goes. the engine burns some of its oil, the more the harder it works
void DieselModel::UpdateOil(double const Revolutions, double const OilTemperature, double const Timestep)
{
	if (false == HasOil())
	{
		return;
	}
	auto const idle{config.idleRevolutions / 60.0};
	auto const nominal{config.nominalRevolutions / 60.0};
	auto pressure{0.0};
	if (Revolutions >= idle)
	{
		pressure = std::lerp(config.oilIdlePressure, config.oilPressure, (Revolutions - idle) / (nominal - idle));
	}
	else
	{
		pressure = config.oilIdlePressure * Revolutions / idle;
	}
	pressure *= std::clamp(std::sqrt(ViscosityRatio(OilTemperature)), 0.3, 2.5);
	pressure *= 1.0 - wornBearings * Wear();
	// the relief valve
	pressure = std::min(pressure, (config.oilReliefPressure > 0.0 ? config.oilReliefPressure : 1.08 * config.oilPressure));
	auto const minimum{(config.oilMinimum > 0.0 ? config.oilMinimum : 0.6 * config.oilCapacity)};
	oilPressure = pressure * std::clamp((oilVolume - minimum) / (0.1 * config.oilCapacity), 0.0, 1.0);

	// worn rings let the oil past at light load too, sucked into the cylinders short of boost
	auto const wear{Wear()};
	auto const work{std::max(shaftPower, 0.0) + (0.2 + 0.4 * wear) * config.nominalPower * Revolutions / nominal}; // [kW]
	oilBurnt = (oilVolume > 0.0 ? config.oilConsumption * (1.0 + wornOilBurn * wear * wear) * work / 3.6e6 : 0.0);
	oilVolume = std::max(0.0, oilVolume - oilBurnt / oilDensity * Timestep);
}

void DieselModel::UpdateGovernor(DieselModelInputs const &Inputs, double const Revolutions, double const Timestep)
{
	auto const governorOil{Inputs.governorOil || oilPressure >= config.governorOilPressure};
	if (false == Inputs.fuel || overspeedTripped || Inputs.targetRevolutions <= 0.0 || false == governorOil)
	{
		governorIntegral = 0.0;
		rackDemand = 0.0;
	}
	else
	{
		// the centrifugal governor moves the rack by the revolutions the engine is short of, and its compensation takes up
		// what's left of the error in time
		auto const error{(Inputs.targetRevolutions - Revolutions) / (config.nominalRevolutions / 60.0)};
		// the compensation doesn't run on while the rack lags behind or sits at its stop, or the engine would overshoot
		auto const held{error > 0.0 && (rack < rackDemand - 0.01 || rackDemand >= config.rackMax)};
		if (false == held)
		{
			governorIntegral = std::clamp(governorIntegral + config.governorReset * config.governorGain * error * Timestep, 0.0, config.rackMax);
		}
		rackDemand = std::clamp(config.governorGain * error + governorIntegral, 0.0, config.rackMax);
	}
	if (false == config.boostProtection.empty())
	{
		// its servo follows a rising boost at once and a falling one only past its hysteresis
		auto const indicator{BoostProtectionIndicator(boost)};
		protectionIndicator = std::clamp(protectionIndicator, indicator, indicator + config.boostProtectionHysteresis);
		rackLimit = (protectionIndicator - config.rackZero) / (config.rackNominal - config.rackZero);
	}
	else
	{
		// the boost protection lets the rack give only as much fuel as the charge air burns cleanly
		auto const charge{ChargeAt(std::max(Revolutions, 1.0e-3), 1.0, boost, Inputs.ambientTemperature)};
		rackLimit = charge.air / (stoichiometricRatio * config.lambdaLimit * fuelPerRevolution * std::max(Revolutions, 1.0e-3));
	}
	if (config.startRack > 0.0 && false == runUp)
	{
		rackLimit = std::max(rackLimit, config.startRack);
	}
	auto const target{std::min(rackDemand, rackLimit)};
	auto const step{config.rackRate * Timestep};
	rack = std::clamp(target, rack - step, rack + step);
}

double DieselModel::RackFor(double const Power, double const Revolutions, double const OilTemperature) const
{
	if (Revolutions <= 0.0)
	{
		return 0.0;
	}
	auto const moment{Power * 1000.0 / angular(Revolutions) + FrictionMoment(Revolutions, OilTemperature)};
	auto const fullRackMoment{fuelPerRevolution * fuelHeatingValue * 1000.0 * indicatedEfficiency / angular(1.0)};
	return moment / fullRackMoment;
}

// the load regulator: it turns the excitation of the main generator down while the governor asks for more fuel than the
// engine is to burn at the set revolutions, and up while it asks for less, so that the engine settles at the set
// revolutions with the set power. the boost protection holding the rack back counts as a rack the governor asks for
void DieselModel::UpdateExcitation(DieselModelInputs const &Inputs, double const Timestep)
{
	if (false == Inputs.fuel || overspeedTripped || Inputs.targetRevolutions <= 0.0 || Inputs.targetPower <= 0.0)
	{
		excitation = std::max(0.0, excitation - config.excitationRate * Timestep);
		return;
	}
	auto const rackSet{RackFor(Inputs.targetPower, Inputs.targetRevolutions, Inputs.oilTemperature)};
	// short of revolutions the governor asks for more than the set rack as well
	auto const error{std::clamp((rackSet - rackDemand) / rackSet, -1.0, 1.0)};
	excitation = std::clamp(excitation + config.excitationRate * error * Timestep, 0.0, 1.0);
}

// a cold engine fires only once the starter has turned it long enough for the compression to warm its cylinders; one that has
// fired and run up keeps them warm
void DieselModel::UpdateFiring(DieselModelInputs const &Inputs, double const Revolutions, double const Timestep)
{
	if (config.startTemperature <= 0.0)
	{
		fires = true;
		return;
	}
	auto const idle{config.idleRevolutions / 60.0};
	if (Revolutions < 0.1 * idle)
	{
		running = false;
	}
	if (running)
	{
		fires = true;
		crankingWarmth = 0.0;
		return;
	}
	crankingWarmth += (crankingWarmthRate * Revolutions / idle - crankingWarmth / crankingWarmthLoss) * Timestep;
	fires = Inputs.waterTemperature + crankingWarmth >= config.startTemperature;
	running = fires && Revolutions >= 0.6 * idle;
}

double DieselModel::Update(DieselModelInputs const &Inputs, double const Timestep)
{
	if (false == IsFitted() || Timestep <= 0.0)
	{
		return Inputs.revolutions;
	}
	auto revolutions{std::max(Inputs.revolutions, 0.0)};
	if (config.overspeedRevolutions > 0.0 && revolutions * 60.0 > config.overspeedRevolutions)
	{
		overspeedTripped = true;
	}
	if (config.oilIdleTemperature > 0.0)
	{
		if (Inputs.oilTemperature >= config.oilIdleTemperature)
		{
			oilHot = true;
		}
		else if (Inputs.oilTemperature < config.oilIdleTemperature - oilThermostatHysteresis)
		{
			oilHot = false;
		}
	}
	UpdateFiring(Inputs, revolutions, Timestep);
	if (auto const idle{config.idleRevolutions / 60.0}; revolutions < 0.1 * idle)
	{
		runUp = false;
	}
	else if (revolutions >= 0.9 * idle)
	{
		runUp = true;
	}
	UpdateGovernor(Inputs, revolutions, Timestep);
	UpdateExcitation(Inputs, Timestep);

	auto const charge{ChargeAt(revolutions, rack, boost, Inputs.ambientTemperature)};
	fuelFlow = charge.fuel;
	lambda = charge.lambda;
	// the turbocharger runs up and down with the exhaust energy, slowly against its inertia
	auto const boostTarget{BoostTarget(charge)};
	auto const lag{(boostTarget > boost ? config.turboLag : config.turboLag * 0.5)};
	boost += (boostTarget - boost) * std::min(1.0, Timestep / lag);

	auto const nominal{config.nominalRevolutions / 60.0};
	// the first firings at the speed of the starter burn little of the starting dose: the rest leaves white, and the more of it
	// burns the nearer the engine gets to its idle revolutions
	startUnburnt = 0.0;
	if (config.startRack > 0.0 && false == runUp && fires)
	{
		auto const idle{config.idleRevolutions / 60.0};
		startUnburnt = std::clamp((0.75 * idle - revolutions) / (0.6 * idle), 0.0, 1.0);
	}
	auto const indicated{(fires ? IndicatedMoment(charge, revolutions) * (1.0 - startUnburnt) : 0.0)};
	auto const friction{FrictionMoment(revolutions, Inputs.oilTemperature)};
	auto const share{revolutions / nominal};
	auto const auxiliary{config.auxiliaryPower * share * share};
	auto const load{(Inputs.generatorPower / config.generatorEfficiency + auxiliary) * 1000.0 / angular(std::max(revolutions, 0.05 * nominal))};
	auto starter{0.0};
	if (Inputs.starter)
	{
		// the generator as a series motor: its moment falls as it speeds up, to none at half the idle revolutions
		auto const moment{(config.starterMoment > 0.0 ? config.starterMoment : 3.0 * nominalFrictionMoment)};
		starter = moment * std::max(0.0, 1.0 - revolutions / (0.5 * config.idleRevolutions / 60.0));
	}
	shaftPower = (indicated - friction) * angular(revolutions) / 1000.0;
	revolutions = std::max(0.0, revolutions + (indicated + starter - friction - load) / (config.shaftInertia * angular(1.0)) * Timestep);

	auto const black{std::clamp((smokeLambda - lambda) / (smokeLambda - blackLambda), 0.0, 1.0)};
	soot = black * black * (1.0 - startUnburnt);
	exhaustFlow = ExhaustFlowOf(charge, Inputs.ambientTemperature);
	UpdateOil(revolutions, Inputs.oilTemperature, Timestep);
	return revolutions;
}

} // namespace physics
