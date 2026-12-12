#include "stdafx.h"
#include "doctest.h"

#include "physics/components/fueltank.h"

// the fuel tanks of a diesel-electric (physics/components/fueltank.h): the main tank and the auxiliary one the transfer pump
// keeps full from it, as the ST43 has them (4090 and 240 l)

namespace
{

physics::FuelTanks st43()
{
	physics::FuelTanks tanks;
	tanks.config.mainCapacity = 4090.0;
	tanks.config.auxiliaryCapacity = 240.0;
	tanks.config.transferRate = 1000.0;
	tanks.Fill();
	return tanks;
}

// an hour of the engine and the heater, in steps of a second
void hour(physics::FuelTanks &Tanks, physics::FuelDraw const &Draw)
{
	for (int second = 0; second < 3600; ++second)
	{
		Tanks.Update(Draw, 1.0);
	}
}

} // namespace

TEST_CASE("fuel tanks: the transfer pump keeps the auxiliary tank full, the main one going down")
{
	auto tanks{st43()};
	hour(tanks, {.engine = 400.0, .heater = 0.0, .transfer = true});
	CHECK(tanks.Auxiliary() == doctest::Approx(240.0).epsilon(0.01));
	CHECK(tanks.Main() == doctest::Approx(4090.0 - 400.0).epsilon(0.01));
	CHECK(tanks.MainShare() == doctest::Approx((4090.0 - 400.0) / 4090.0).epsilon(0.01));
	CHECK(tanks.HasFuel());
}

TEST_CASE("fuel tanks: without the transfer pump the heater empties the auxiliary tank, the main one stays")
{
	auto tanks{st43()};
	// the Vapor of the ST43 burns 5.5 l/h: 240 l last it about 44 hours
	for (int hours = 0; hours < 43; ++hours)
	{
		hour(tanks, {.engine = 0.0, .heater = 5.5, .transfer = false});
	}
	CHECK(tanks.HasFuel());
	hour(tanks, {.engine = 0.0, .heater = 5.5, .transfer = false});
	hour(tanks, {.engine = 0.0, .heater = 5.5, .transfer = false});
	CHECK_FALSE(tanks.HasFuel());
	CHECK(tanks.Auxiliary() == 0.0);
	CHECK(tanks.Main() == 4090.0);
}

TEST_CASE("fuel tanks: the main tank empty, the engine runs on what's left in the auxiliary one")
{
	auto tanks{st43()};
	tanks.SetLevels(10.0, 240.0);
	hour(tanks, {.engine = 200.0, .heater = 0.0, .transfer = true});
	CHECK(tanks.Main() == 0.0);
	CHECK(tanks.Auxiliary() == doctest::Approx(50.0).epsilon(0.01));
	hour(tanks, {.engine = 200.0, .heater = 0.0, .transfer = true});
	CHECK_FALSE(tanks.HasFuel());
}

TEST_CASE("fuel tanks: a single tank, and none")
{
	physics::FuelTanks single;
	single.config.mainCapacity = 100.0;
	single.Fill();
	hour(single, {.engine = 60.0, .heater = 0.0, .transfer = false});
	CHECK(single.Main() == doctest::Approx(40.0).epsilon(0.01));
	hour(single, {.engine = 60.0, .heater = 0.0, .transfer = false});
	CHECK_FALSE(single.HasFuel());

	// without a capacity the vehicle never runs dry, as before
	physics::FuelTanks none;
	hour(none, {.engine = 60.0, .heater = 0.0, .transfer = true});
	CHECK_FALSE(none.IsFitted());
	CHECK(none.HasFuel());
}
