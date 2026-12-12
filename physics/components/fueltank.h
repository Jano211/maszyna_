/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/

// the fuel tanks of a diesel-electric, held by physics::Vehicle as fuelTanks (FuelCapacity=, FuelAuxCapacity= and
// FuelTransfer= of the Engine: section): the main tank, and the auxiliary (service) tank the transfer pump keeps full from
// it, which the engine and the heater draw from (the ST43: 4090 and 240 l). without an auxiliary tank they draw from the
// main one. without FuelCapacity the vehicle has no tank and never runs dry, as before

#pragma once

#include <algorithm>

namespace physics
{

// what is drawn from the tanks in a step [l/h], and whether the transfer pump runs
struct FuelDraw
{
	double engine{0.0};
	double heater{0.0};
	bool transfer{false};
};

class FuelTanks
{
  public:
	struct Config
	{
		double mainCapacity{0.0}; // [l]
		double auxiliaryCapacity{0.0}; // [l]; 0, none
		double transferRate{1000.0}; // of the transfer pump [l/h], estimated
	};
	Config config;

	bool IsFitted() const { return config.mainCapacity > 0.0; }
	// both tanks full, as the vehicle is placed
	void Fill()
	{
		main = config.mainCapacity;
		auxiliary = config.auxiliaryCapacity;
	}
	// the transfer pump tops the auxiliary tank up from the main one, then the engine and the heater draw from it
	void Update(FuelDraw const &Draw, double const Timestep)
	{
		if (false == IsFitted())
		{
			return;
		}
		auto const hours{Timestep / 3600.0};
		auto const drawn{(Draw.engine + Draw.heater) * hours};
		if (config.auxiliaryCapacity <= 0.0)
		{
			main = std::max(0.0, main - drawn);
			return;
		}
		if (Draw.transfer)
		{
			auto const moved{std::min({config.transferRate * hours, config.auxiliaryCapacity - auxiliary, main})};
			main -= moved;
			auxiliary += moved;
		}
		auxiliary = std::max(0.0, auxiliary - drawn);
	}
	// the engine and the heater get fuel: no tank, or some in the one they draw from
	bool HasFuel() const { return false == IsFitted() || (config.auxiliaryCapacity > 0.0 ? auxiliary : main) > 0.0; }
	double Main() const { return main; } // [l]
	double Auxiliary() const { return auxiliary; } // [l]
	// of the main tank, 0 (empty) .. 1 (full), for its float gauge
	double MainShare() const { return IsFitted() ? main / config.mainCapacity : 0.0; }
	// the fuel as a snapshot of the simulation had it
	void SetLevels(double const MainLevel, double const AuxiliaryLevel)
	{
		main = std::clamp(MainLevel, 0.0, config.mainCapacity);
		auxiliary = std::clamp(AuxiliaryLevel, 0.0, config.auxiliaryCapacity);
	}

  private:
	double main{0.0};
	double auxiliary{0.0};
};

} // namespace physics
