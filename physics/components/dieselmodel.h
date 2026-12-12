/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/

// the working of a turbocharged diesel engine of a diesel-electric vehicle, held by physics::Vehicle as dieselModel:
// the governor and the fuel rack with the smoke limiter (the boost protection of the governor), the turbocharger,
// the air and the fuel the cylinders get and their ratio, the moments on the crankshaft, the load regulator which
// sets the excitation of the main generator, and the exhaust the smoke comes from. it is defined by the optional
// DieselModel: section of the .fiz; without it (or with the dieselmodel switch of eu07.ini off) the vehicle keeps
// the engine of the Engine: section and its WWList as before.
// the model is deterministic: the same inputs give the same state on every machine, as the multiplayer needs.

#pragma once

#include <string_view>
#include <utility>
#include <vector>

namespace physics
{

// what the vehicle gives the engine in a step
struct DieselModelInputs
{
	double revolutions{0.0}; // of the crankshaft at the start of the step [1/s]
	double targetRevolutions{0.0}; // the governor is set to [1/s], by the master controller
	double targetPower{0.0}; // the engine is to give at the target revolutions [kW], by the master controller
	double generatorPower{0.0}; // the main generator gives the traction motors [kW]
	double ambientTemperature{15.0}; // of the air the engine takes in [°C]
	double oilTemperature{70.0}; // [°C]
	double waterTemperature{70.0}; // of the cooling water [°C]
	bool fuel{false}; // the injection pumps get fuel and the governor isn't tripped
	bool starter{false}; // the main generator turns the engine as a starter motor
	bool governorOil{false}; // the auxiliary oil pump feeds the governor
};

class DieselModel
{
  public:
	// the definition: the engine from its papers, and where they say nothing, values worked out or estimated (marked)
	struct Config
	{
		int cylinders{0};
		double bore{0.0}; // [m]
		double stroke{0.0}; // [m]
		double nominalPower{0.0}; // at the crankshaft at the nominal revolutions [kW]
		double nominalRevolutions{0.0}; // [rpm]
		double idleRevolutions{0.0}; // [rpm]
		double overspeedRevolutions{0.0}; // the centrifugal safety switch stops the engine over them [rpm]; 0, none
		double fuelConsumption{0.0}; // specific, at the nominal power [g/kWh]
		double boostPressure{0.0}; // of the charge air over the atmosphere at the nominal power [bar]
		double exhaustTemperature{450.0}; // before the turbine at the nominal power [°C]
		double auxiliaryPower{0.0}; // the auxiliaries driven by the engine take at the nominal revolutions [kW]
		double generatorEfficiency{0.93}; // of the main generator, estimated
		// estimated: the papers give no figures for these
		double shaftInertia{1000.0}; // of the engine with the generator, at the crankshaft [kg m2]
		double turboLag{2.5}; // the time constant of the turbocharger running up [s]; it runs down at half of it
		double lambdaLimit{1.6}; // the least air to fuel ratio (over the stoichiometric one) the smoke limiter lets the rack give
		// the boost protection of the governor from its papers, in place of lambdaLimit: the boost [bar] and the most of the
		// governor's power indicator it lets the rack go to, rising; over the last boost it lets the rack go. empty, none
		std::vector<std::pair<double, double>> boostProtection;
		// the governor's power indicator with no fuel and at the fill of the nominal power, the scale of the boost protection
		double rackZero{0.0};
		double rackNominal{1.0};
		// the boost protection follows a falling boost only this much of the power indicator behind its table
		double boostProtectionHysteresis{0.0};
		// the governor moves the rack only with oil of this pressure [MPa], from the auxiliary oil pump or the engine's own
		// circuit; without it the servo's spring shuts the fuel. 0, it always has oil
		double governorOilPressure{0.0};
		// the starting dose of the governor, of the fill at the nominal power: until the engine first runs up to its idle
		// revolutions the rack may go this far past the boost protection, and the first firings puff black. 0, none
		double startRack{0.0};
		double frictionShare{0.08}; // of the nominal moment lost to friction at the nominal revolutions, oil at 70 °C
		double volumetricEfficiency{0.95}; // of the cylinders, against the charge air density
		double compressorEfficiency{0.75}; // isentropic, heats the charge air (no charge air cooler)
		double governorGain{8.0}; // of the rack per share of the nominal revolutions the engine is under the set ones
		double governorReset{0.5}; // the governor's compensation takes up the remaining error at this rate [1/s]
		double rackRate{1.0}; // the most the servo moves the rack in a second, of its full travel
		double rackMax{1.1}; // the rack's stop, of the fill at the nominal power
		double excitationRate{0.5}; // the load regulator runs over its whole range in 1/rate seconds at a full rack error
		double starterMoment{0.0}; // of the main generator turning the engine from rest [N m]; 0, worked out from the power
		// the oil: the pressures of the pump driven by the engine with the oil at 70 °C [MPa]; 0, the oil isn't modelled
		double oilPressure{0.0}; // at the nominal revolutions
		double oilIdlePressure{0.0}; // at the idle revolutions
		double oilTripPressure{0.0}; // the pressure switch stops the running engine under it
		double oilStartPressure{0.0}; // the engine starts only over it
		double oilCapacity{0.0}; // of the sump [l]
		double oilMinimum{0.0}; // the pump draws air under this much oil [l]; 0, at 60 % of the capacity (estimated)
		double oilConsumption{0.0}; // burnt at the nominal power [g/kWh]
		double oilReliefPressure{0.0}; // the relief valve lets the oil back to the sump over it [MPa]; 0, a little over oilPressure
		// the oil thermostat sets the engine to idling over it [°C]; 0, none
		double oilIdleTemperature{0.0};
		// the cooling water the engine starts at at once [°C]; colder, it fires only after the starter has turned it a while
		// (estimated) and wears its cylinders; 0, it always fires
		double startTemperature{0.0};
		// of the engine, 0 (new) .. 1 (worn out), estimated in its effects: the worn rings let the oil past into the cylinders,
		// at light load most, and the compression out; the worn bearings let the oil pressure down
		double wear{0.0};
		// the turbocharger works (Turbo=no: a dead one, the engine breathes the air around and the boost protection holds the
		// rack back to it)
		bool turbocharger{true};
		// its kinematic viscosity at 40 and 100 °C [cSt], SAE 30 unless the definition names another grade (OilGrade)
		double oilViscosity40{100.0};
		double oilViscosity100{11.0};
	};
	Config config;

	// whether the definition gives the engine
	bool IsFitted() const
	{
		return config.cylinders > 0 && config.bore > 0.0 && config.stroke > 0.0 && config.nominalPower > 0.0 && config.nominalRevolutions > 0.0 &&
		       config.idleRevolutions > 0.0 && config.fuelConsumption > 0.0;
	}
	// works out what follows from the definition; once, after it's read
	void Setup();
	// the step of the engine; returns the revolutions of the crankshaft at its end [1/s]
	double Update(DieselModelInputs const &Inputs, double Timestep);
	// the engine as the vehicle is placed: stopped, or idling with the turbocharger at rest
	void Reset();
	// the overspeed safety switch set back by hand
	void ResetOverspeed() { overspeedTripped = false; }

	// the fuel rack of the injection pumps, of the fill at the nominal power
	double Rack() const { return rack; }
	// the fill the governor asks for, before the smoke limiter
	double RackDemand() const { return rackDemand; }
	// the fill the smoke limiter allows at the present boost
	double RackLimit() const { return rackLimit; }
	// the charge air over the atmosphere [bar]
	double Boost() const { return boost; }
	// the air to fuel ratio over the stoichiometric one; a large number with no fuel
	double Lambda() const { return lambda; }
	// the fuel the engine burns [kg/s]
	double FuelFlow() const { return fuelFlow; }
	// the power the engine gives the crankshaft, friction taken off [kW]
	double ShaftPower() const { return shaftPower; }
	// the share of the target power the load regulator lets the main generator take, 0..1
	double Excitation() const { return excitation; }
	// the power the main generator may give the traction motors now [kW]
	double GeneratorPowerLimit(double TargetPower) const { return excitation * TargetPower; }
	// the rack the engine gives Power [kW] at the crankshaft with at Revolutions [1/s], of the fill at the nominal power
	double RackFor(double Power, double Revolutions, double OilTemperature) const;
	// the boost protection holds the rack under what the governor asks for
	bool IsBoostLimited() const { return rackDemand > rackLimit + 0.01; }
	// the viscosities at 40 and 100 °C of the oil of the grade (SAE 30, 10W40...); returns whether the grade is known
	bool SetOilGrade(std::string_view Grade);
	// whether the definition gives the oil
	bool HasOil() const { return config.oilPressure > 0.0 && config.oilIdlePressure > 0.0 && config.oilCapacity > 0.0; }
	// the pressure the pump driven by the engine gives [MPa]
	double OilPressure() const { return oilPressure; }
	// the oil in the sump [l]
	double OilVolume() const { return oilVolume; }
	// the oil the engine burns [kg/s]
	double OilBurnt() const { return oilBurnt; }
	// the soot of the exhaust, 0 (clear) .. 1 (black)
	double Soot() const { return soot; }
	// the share of the fuel of a starting engine which leaves unburnt as white smoke, 0..1: all of it at the first firings
	// at the speed of the starter, none from 3/4 of the idle revolutions (estimated)
	double StartUnburnt() const { return startUnburnt; }
	// the oil thermostat has set the engine to idling
	bool IsOilHot() const { return oilHot; }
	// whether the engine fires: a cold one only after the starter has turned it a while
	bool Fires() const { return fires; }
	// the exhaust leaving the stack at the nominal power, past the turbine [°C]
	double NominalStackTemperature() const;
	// the flow of the exhaust against the one at the nominal power
	double ExhaustShare() const { return exhaustFlow / nominalExhaustFlow; }
	bool IsOverspeedTripped() const { return overspeedTripped; }

  private:
	// what the cylinders get at the revolutions, the rack and the boost of the step
	struct Charge
	{
		double air{0.0}; // [kg/s]
		double fuel{0.0}; // [kg/s]
		double lambda{0.0};
	};
	Charge ChargeAt(double Revolutions, double Rack, double Boost, double Ambient) const;
	double ChargeAirDensity(double Boost, double Ambient) const;
	double IndicatedMoment(Charge const &Fuel, double Revolutions) const;
	double FrictionMoment(double Revolutions, double OilTemperature) const;
	double BoostTarget(Charge const &Fuel) const;
	double ExhaustFlowOf(Charge const &Fuel, double Ambient) const;
	void UpdateGovernor(DieselModelInputs const &Inputs, double Revolutions, double Timestep);
	void UpdateExcitation(DieselModelInputs const &Inputs, double Timestep);
	void UpdateOil(double Revolutions, double OilTemperature, double Timestep);
	double ViscosityRatio(double OilTemperature) const;
	double BoostProtectionIndicator(double Boost) const;
	void UpdateFiring(DieselModelInputs const &Inputs, double Revolutions, double Timestep);
	double Wear() const;

	// worked out by Setup() from the definition
	double displacement{0.0}; // of the engine [m3]
	double fuelPerRevolution{0.0}; // at a full rack [kg]
	double nominalFuelFlow{0.0}; // [kg/s]
	double nominalLambda{2.0}; // the air to fuel ratio at the nominal power
	double indicatedEfficiency{0.0}; // of the fuel's heat into the moment on the pistons, the air plentiful
	double nominalFrictionMoment{0.0}; // [N m]
	double nominalExhaustFlow{1.0}; // [m3/s]
	// the state
	double rack{0.0};
	double rackDemand{0.0};
	double rackLimit{0.0};
	double protectionIndicator{0.0}; // where the servo of the boost protection holds the power indicator
	double governorIntegral{0.0};
	double boost{0.0};
	double lambda{0.0};
	double fuelFlow{0.0};
	double shaftPower{0.0};
	double excitation{0.0};
	double soot{0.0};
	double startUnburnt{0.0};
	double exhaustFlow{0.0}; // leaving the stack [m3/s]
	double oilPressure{0.0};
	double oilVolume{0.0};
	double oilBurnt{0.0};
	bool overspeedTripped{false};
	bool oilHot{false};
	bool fires{true};
	bool running{false}; // fired and run up: the cylinders are warm
	bool runUp{false}; // run up to its idle revolutions since it last stood: the starting dose is over
	double crankingWarmth{0.0}; // the starter turning the cold engine warms its cylinders by this much [K]
};

} // namespace physics
