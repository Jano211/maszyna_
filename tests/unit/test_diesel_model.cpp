#include "stdafx.h"
#include "doctest.h"

#include "physics/components/dieselmodel.h"

#include <algorithm>
#include <array>
#include <cmath>

// the working of a turbocharged diesel engine (physics/components/dieselmodel.h), on the engine of the ST43: the Sulzer
// 12LDA28 of "Lokomotywy spalinowe serii ST43" (WKŁ 1975), p. 28 (the engine), 59-65 (the governor), 89 (the boost),
// 105-110 (the main generator) and table 12-1 (the overspeed switch)

namespace
{

double const step{0.02}; // [s]
double const idle{350.0 / 60.0}; // [1/s]
double const nominal{750.0 / 60.0}; // [1/s]

physics::DieselModel st43()
{
	physics::DieselModel engine;
	auto &config{engine.config};
	config.cylinders = 12;
	config.bore = 0.28;
	config.stroke = 0.36;
	config.nominalPower = 1545.0; // 2100 KM
	config.nominalRevolutions = 750.0;
	config.idleRevolutions = 350.0;
	config.overspeedRevolutions = 885.0;
	config.fuelConsumption = 235.2; // 173 g/KMh
	config.boostPressure = 1.08; // 1.1 kG/cm2; the boost protection lets the rack go a little under it (Bonta, fig. 11.19)
	config.exhaustTemperature = 600.0; // before the turbine (Bonta, p. 224); 475 °C past it (DTR)
	config.auxiliaryPower = 103.0; // 140 KM
	// p. 70-78: 3.8 and 2.3 kG/cm2 at 750 and 350 rpm with the oil at 70 °C, the switch at 0.85, 840 l, at most 2 g/KMh
	config.oilPressure = 0.373;
	config.oilIdlePressure = 0.226;
	config.oilTripPressure = 0.083;
	config.oilStartPressure = 0.113;
	config.oilCapacity = 840.0;
	config.oilConsumption = 2.7;
	config.oilReliefPressure = 0.373; // the relief valve opens at 3.8 kG/cm2
	engine.Setup();
	return engine;
}

// the engine with the main generator taking all the load regulator lets it, a heavy train starting
struct Run
{
	physics::DieselModel engine{st43()};
	double revolutions{idle};
	double generatorPower{0.0};
	double highestSoot{0.0};
	bool limited{false}; // the boost protection held the rack back

	void For(double const Seconds, double const Target, double const TargetPower, bool const Fuel = true)
	{
		for (auto time{0.0}; time < Seconds; time += step)
		{
			physics::DieselModelInputs inputs;
			inputs.revolutions = revolutions;
			inputs.targetRevolutions = Target;
			inputs.targetPower = TargetPower;
			inputs.generatorPower = generatorPower;
			inputs.fuel = Fuel;
			revolutions = engine.Update(inputs, step);
			generatorPower = engine.GeneratorPowerLimit(TargetPower);
			highestSoot = std::max(highestSoot, engine.Soot());
			limited = limited || engine.RackDemand() > engine.RackLimit() + 0.01;
		}
	}
};

} // namespace

TEST_CASE("diesel model: the ST43 engine at full power gives its papers' figures")
{
	Run run;
	run.For(30.0, idle, 0.0);
	run.For(180.0, nominal, 1545.0);
	auto const &engine{run.engine};
	// 750 rpm, 2100 KM at the crankshaft, 173 g/KMh, 1.1 kG/cm2 of boost
	CHECK(run.revolutions * 60.0 == doctest::Approx(750.0).epsilon(0.01));
	CHECK(engine.ShaftPower() == doctest::Approx(1545.0).epsilon(0.03));
	CHECK(engine.FuelFlow() * 3.6e6 / engine.ShaftPower() == doctest::Approx(235.2).epsilon(0.03));
	CHECK(engine.Boost() == doctest::Approx(1.08).epsilon(0.05));
	// 5.6 to 6.2 kg/min of fuel (ICL manual)
	CHECK(engine.FuelFlow() * 60.0 > 5.6);
	CHECK(engine.FuelFlow() * 60.0 < 6.2);
	// the exhaust leaves the stack at about 475 °C (DTR)
	CHECK(engine.NominalStackTemperature() == doctest::Approx(475.0).epsilon(0.03));
	// the main generator gives 1350 kW at its terminals, 140 KM going to the auxiliaries
	CHECK(run.generatorPower == doctest::Approx(1350.0).epsilon(0.03));
	// burning cleanly, the exhaust a light haze
	CHECK(engine.Lambda() > 1.9);
	CHECK(engine.Soot() < 0.15);
	CHECK(engine.ExhaustShare() == doctest::Approx(1.0).epsilon(0.05));
}

TEST_CASE("diesel model: notched up from idle the engine smokes until the turbocharger runs up")
{
	Run run;
	run.For(30.0, idle, 0.0);
	CHECK(run.revolutions * 60.0 == doctest::Approx(350.0).epsilon(0.01));
	CHECK(run.engine.Soot() < 0.05);

	run.For(2.0, nominal, 1545.0);
	// the load regulator holds the generator back while the engine runs up
	CHECK(run.generatorPower < 100.0);
	run.For(6.0, nominal, 1545.0);
	// the governor asked for more fuel than the charge air burns cleanly, the boost protection held it back...
	CHECK(run.limited);
	// ...and the engine smoked all the same, the air short of the clean ratio
	CHECK(run.highestSoot > 0.1);
	// the engine didn't overshoot the set revolutions much
	CHECK(run.revolutions * 60.0 < 770.0);

	run.highestSoot = 0.0;
	run.For(120.0, nominal, 1545.0);
	CHECK(run.engine.Soot() < 0.15);
}

TEST_CASE("diesel model: with the fuel cut the engine stops")
{
	Run run;
	run.For(30.0, idle, 0.0);
	run.For(60.0, idle, 0.0, false);
	CHECK(run.revolutions < 0.01 * idle);
	CHECK(run.engine.FuelFlow() == 0.0);
}

TEST_CASE("diesel model: over 885 rpm the safety switch stops the engine until it's set back")
{
	Run run;
	run.For(30.0, idle, 0.0);
	// the generator dropping its full load at once with a governor gone wrong: the engine runs away
	run.revolutions = 900.0 / 60.0;
	run.For(60.0, nominal, 1545.0);
	CHECK(run.engine.IsOverspeedTripped());
	CHECK(run.revolutions < 0.01 * idle);

	run.engine.ResetOverspeed();
	run.revolutions = idle;
	run.For(30.0, idle, 0.0);
	CHECK(run.revolutions * 60.0 == doctest::Approx(350.0).epsilon(0.01));
}

TEST_CASE("diesel model: the same steps give the same engine")
{
	Run first;
	Run second;
	first.For(20.0, nominal, 1545.0);
	second.For(20.0, nominal, 1545.0);
	CHECK(first.revolutions == second.revolutions);
	CHECK(first.engine.Boost() == second.engine.Boost());
}

TEST_CASE("diesel model: the oil pressure follows the revolutions and the viscosity of the oil")
{
	Run run;
	run.For(30.0, idle, 0.0);
	CHECK(run.engine.OilPressure() == doctest::Approx(0.226).epsilon(0.02));
	run.For(120.0, nominal, 1545.0);
	CHECK(run.engine.OilPressure() == doctest::Approx(0.373).epsilon(0.03));
	// burning its oil at full power
	CHECK(run.engine.OilVolume() < 840.0);
	CHECK(run.engine.OilVolume() > 839.0);

	// cold, thick oil holds a higher pressure at idle
	physics::DieselModel cold{st43()};
	physics::DieselModelInputs inputs;
	inputs.revolutions = idle;
	inputs.targetRevolutions = idle;
	inputs.fuel = true;
	inputs.oilTemperature = 30.0;
	cold.Update(inputs, step);
	CHECK(cold.OilPressure() > 0.3);
}

TEST_CASE("diesel model: a worn engine burns its oil, at idle most, and loses power and oil pressure")
{
	Run fresh;
	Run worn;
	worn.engine.config.wear = 0.5;
	fresh.For(30.0, idle, 0.0);
	worn.For(30.0, idle, 0.0);
	// a new engine burns a few per cent of its fuel's weight in oil at idle, a worn one many times more
	CHECK(fresh.engine.OilBurnt() / fresh.engine.FuelFlow() < 0.05);
	CHECK(worn.engine.OilBurnt() / worn.engine.FuelFlow() > 0.1);
	CHECK(worn.engine.OilPressure() < 0.9 * fresh.engine.OilPressure());

	auto const idleShare{worn.engine.OilBurnt() / worn.engine.FuelFlow()};

	fresh.For(180.0, nominal, 1545.0);
	worn.For(180.0, nominal, 1545.0);
	CHECK(worn.engine.ShaftPower() < 0.97 * fresh.engine.ShaftPower());
	// under load less of its oil against the fuel than at idle
	CHECK(worn.engine.OilBurnt() / worn.engine.FuelFlow() < 0.5 * idleShare);
	CHECK(worn.engine.OilVolume() < fresh.engine.OilVolume());
}

TEST_CASE("diesel model: a worn out engine burns more oil than fuel at idle, its oil pressure just over the switch")
{
	Run worn;
	worn.engine.config.wear = 1.0;
	worn.For(30.0, idle, 0.0);
	CHECK(worn.engine.OilBurnt() > worn.engine.FuelFlow());
	CHECK(worn.engine.OilPressure() > worn.engine.config.oilTripPressure);
	CHECK(worn.engine.OilPressure() < 1.2 * worn.engine.config.oilTripPressure);
	worn.For(180.0, nominal, 1545.0);
	CHECK(worn.engine.ShaftPower() < 0.75 * 1545.0);
}

TEST_CASE("diesel model: without its turbocharger the boost protection holds the engine back, smoking")
{
	Run dead;
	dead.engine.config.turbocharger = false;
	dead.For(30.0, idle, 0.0);
	dead.For(180.0, nominal, 1545.0);
	CHECK(dead.engine.Boost() == doctest::Approx(0.0));
	CHECK(dead.limited);
	CHECK(dead.engine.Lambda() == doctest::Approx(dead.engine.config.lambdaLimit).epsilon(0.02));
	CHECK(dead.engine.Soot() > 0.4);
	CHECK(dead.engine.ShaftPower() < 0.75 * 1545.0);
}

TEST_CASE("diesel model: the grade of the oil sets its viscosity")
{
	auto pressureWith{[](std::string_view const Grade, double const Temperature) {
		auto engine{st43()};
		REQUIRE(engine.SetOilGrade(Grade));
		engine.Setup();
		physics::DieselModelInputs inputs;
		inputs.revolutions = idle;
		inputs.targetRevolutions = idle;
		inputs.fuel = true;
		inputs.oilTemperature = Temperature;
		engine.Update(inputs, step);
		return engine.OilPressure();
	}};
	// the papers' oil at 70 °C gives the papers' pressure
	CHECK(pressureWith("SAE30", 70.0) == doctest::Approx(0.226).epsilon(0.02));
	// a thicker oil holds more, a thinner one less
	CHECK(pressureWith("10W60", 70.0) > pressureWith("SAE30", 70.0));
	CHECK(pressureWith("0W20", 70.0) < pressureWith("SAE30", 70.0));
	// a multigrade is thinner cold than the monograde of its hot viscosity
	CHECK(pressureWith("10W40", 60.0) < pressureWith("SAE40", 60.0));

	physics::DieselModel engine;
	CHECK_FALSE(engine.SetOilGrade("castrol"));
}

namespace
{

// the boost protection of the governor of the ST43 (Bonta, fig. 11.19): the boost [bar] against the power indicator
void boostProtection(physics::DieselModel &Engine)
{
	Engine.config.boostProtection = {{0.06, 4.0}, {0.1, 4.6}, {0.18, 4.9}, {0.25, 5.25}, {0.34, 5.7}, {0.44, 6.05},
	                                 {0.56, 6.45}, {0.67, 6.85}, {0.77, 7.25}, {0.88, 7.65}, {1.02, 8.0}};
	Engine.config.rackZero = 0.5;
	Engine.config.rackNominal = 8.2;
}

} // namespace

TEST_CASE("diesel model: the boost protection from the governor's papers holds a dead turbocharger's engine to half a rack")
{
	Run dead;
	boostProtection(dead.engine);
	dead.engine.config.turbocharger = false;
	dead.For(30.0, idle, 0.0);
	dead.For(180.0, nominal, 1545.0);
	// no boost lets the power indicator go to 4 of the 8.2 of the nominal fill
	CHECK(dead.engine.RackLimit() == doctest::Approx((4.0 - 0.5) / (8.2 - 0.5)).epsilon(0.01));
	CHECK(dead.engine.Rack() == doctest::Approx(dead.engine.RackLimit()).epsilon(0.02));
	CHECK(dead.engine.ShaftPower() < 0.5 * 1545.0);

	Run healthy;
	boostProtection(healthy.engine);
	healthy.For(30.0, idle, 0.0);
	healthy.For(180.0, nominal, 1545.0);
	// at the nominal boost it lets the rack go and the engine gives its power
	CHECK(healthy.engine.ShaftPower() == doctest::Approx(1545.0).epsilon(0.03));
}

TEST_CASE("diesel model: the oil relief valve and the oil thermostat")
{
	Run run;
	run.For(30.0, idle, 0.0);
	run.For(60.0, 820.0 / 60.0, 0.0);
	// over the nominal revolutions the valve holds the pressure at 3.8 kG/cm2
	CHECK(run.engine.OilPressure() <= 0.373 + 1.0e-6);

	physics::DieselModel engine{st43()};
	engine.config.oilIdleTemperature = 89.0;
	physics::DieselModelInputs inputs;
	inputs.revolutions = idle;
	inputs.targetRevolutions = idle;
	inputs.fuel = true;
	inputs.oilTemperature = 90.0;
	engine.Update(inputs, step);
	CHECK(engine.IsOilHot());
	inputs.oilTemperature = 87.0;
	engine.Update(inputs, step);
	CHECK(engine.IsOilHot());
	inputs.oilTemperature = 84.0;
	engine.Update(inputs, step);
	CHECK_FALSE(engine.IsOilHot());
}

TEST_CASE("diesel model: under 40 °C of the cooling water the engine fires only after a long while on the starter")
{
	// the starter turning the engine at about 150 rpm until it fires and runs up past 60 % of the idle revolutions
	auto const startAt{[](double const Water) {
		physics::DieselModel engine{st43()};
		engine.config.startTemperature = 40.0;
		engine.Reset();
		auto revolutions{0.0};
		auto time{0.0};
		while (time < 300.0 && revolutions < 0.6 * idle)
		{
			physics::DieselModelInputs inputs;
			inputs.revolutions = revolutions;
			inputs.targetRevolutions = idle;
			inputs.fuel = true;
			inputs.starter = true;
			inputs.waterTemperature = Water;
			revolutions = engine.Update(inputs, step);
			time += step;
		}
		return time;
	}};
	auto const warm{startAt(45.0)};
	auto const cool{startAt(25.0)};
	auto const cold{startAt(5.0)};
	CHECK(warm < 10.0);
	CHECK(cool > warm + 10.0);
	CHECK(cold > cool + 20.0);
	// frozen, the starter can't warm it enough
	CHECK(startAt(-20.0) >= 300.0);
}

TEST_CASE("diesel model: the boost protection follows a falling boost only past its hysteresis")
{
	Run run;
	boostProtection(run.engine);
	run.engine.config.boostProtectionHysteresis = 0.7;
	run.For(30.0, idle, 0.0);
	run.For(180.0, nominal, 1545.0);
	// the load taken off at the nominal revolutions: the boost runs down, the protection lags behind it
	run.For(3.0, nominal, 0.0);
	auto const boost{run.engine.Boost()};
	auto const indicator{run.engine.config.rackZero + run.engine.RackLimit() * (run.engine.config.rackNominal - run.engine.config.rackZero)};
	// the indicator the table gives at that boost
	auto const curveAt{[&run](double const Boost) {
		auto const &table{run.engine.config.boostProtection};
		auto const next{std::ranges::find_if(table, [Boost](auto const &Point) { return Point.first > Boost; })};
		auto const &previous{*(next - 1)};
		return std::lerp(previous.second, next->second, (Boost - previous.first) / (next->first - previous.first));
	}};
	CHECK(boost < 0.9);
	CHECK(indicator > curveAt(boost) + 0.1);
	// the boost runs on a step after the governor read it
	CHECK(indicator <= curveAt(boost) + 0.7 + 0.02);
}

TEST_CASE("diesel model: without oil for the governor its servo shuts the fuel")
{
	Run run;
	run.engine.config.governorOilPressure = 0.177; // the valve to the governor opens at 1.8 kgf/cm2
	run.For(30.0, idle, 0.0);
	// the engine's own circuit feeds the governor at idle (2.3 kG/cm2)
	CHECK(run.engine.Rack() > 0.05);
	CHECK(run.revolutions == doctest::Approx(idle).epsilon(0.02));
	// worn bearings let the pressure down under the valve: the engine stops
	run.engine.config.wear = 1.0;
	run.For(60.0, idle, 0.0);
	CHECK(run.engine.Rack() == doctest::Approx(0.0));
	CHECK(run.revolutions < 0.5 * idle);
}

TEST_CASE("diesel model: the starting dose leaves white at the first firings, then black near idle, then the boost protection takes over")
{
	// the starter turning the engine from rest, the fuel on after a second, until it's past 95 % of the idle revolutions
	auto const start{[](double const StartRack) {
		physics::DieselModel engine{st43()};
		boostProtection(engine);
		engine.config.startRack = StartRack;
		engine.Setup();
		auto revolutions{0.0};
		auto highestSoot{0.0};
		auto highestRevolutions{0.0};
		auto whiteUntil{0.0}; // the last time most of the fuel left unburnt
		auto sootFrom{-1.0}; // the first time the exhaust sooted
		for (auto time{0.0}; time < 20.0; time += step)
		{
			physics::DieselModelInputs inputs;
			inputs.revolutions = revolutions;
			inputs.targetRevolutions = idle;
			inputs.fuel = time > 1.0;
			inputs.starter = revolutions < 0.95 * idle && time < 10.0;
			inputs.governorOil = true;
			revolutions = engine.Update(inputs, step);
			highestSoot = std::max(highestSoot, engine.Soot());
			if (engine.StartUnburnt() > 0.5)
			{
				whiteUntil = time;
			}
			if (sootFrom < 0.0 && engine.Soot() > 0.5)
			{
				sootFrom = time;
			}
			highestRevolutions = std::max(highestRevolutions, revolutions);
		}
		return std::array<double, 6>{highestSoot, highestRevolutions, engine.Soot(), revolutions, whiteUntil, sootFrom};
	}};
	auto const plain{start(0.0)};
	auto const dosed{start(1.0)};
	MESSAGE("soot at the start: ", plain[0], " without the dose, ", dosed[0], " with it");
	CHECK(plain[0] < 0.05);
	CHECK(dosed[0] > 0.6);
	// white for a while first, grey as it burns more, black only after it
	CHECK(dosed[4] > 2.0);
	CHECK(dosed[5] > dosed[4]);
	// it settles at idle, clean, without tripping the overspeed switch
	CHECK(dosed[2] == doctest::Approx(0.0));
	CHECK(dosed[3] == doctest::Approx(idle).epsilon(0.02));
	CHECK(60.0 * dosed[1] < 400.0);
}
