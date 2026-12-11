#include "stdafx.h"
#include "doctest.h"

#include "physics/components/dieselmodel.h"

#include <algorithm>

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
	config.boostPressure = 1.08; // 1.1 kG/cm2
	config.exhaustTemperature = 475.0;
	config.auxiliaryPower = 103.0; // 140 KM
	// p. 70-78: 3.8 and 2.3 kG/cm2 at 750 and 350 rpm with the oil at 70 °C, the switch at 0.85, 840 l, at most 2 g/KMh
	config.oilPressure = 0.373;
	config.oilIdlePressure = 0.226;
	config.oilTripPressure = 0.083;
	config.oilStartPressure = 0.113;
	config.oilCapacity = 840.0;
	config.oilConsumption = 2.7;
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
