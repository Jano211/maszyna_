# The diesel engine model of the diesel-electrics (`DieselModel:`)

`physics/components/dieselmodel.h` runs the engine of a diesel-electric from the figures of its papers instead of the
revolutions and powers of its `WWList`: the governor and the fuel rack, the smoke limiter, the turbocharger, the air and
fuel the cylinders get, the moments on the crankshaft and the load regulator that sets the excitation of the main
generator. The smoke follows from it: as thick as the soot of the exhaust (the air to fuel ratio), as fast as the flow
of the exhaust against the one at the nominal power.

It works only for a vehicle whose `.fiz` has the `DieselModel:` section, and only with `physics.dieselmodel yes` in
`eu07.ini` (the default). Without the section, or with the switch off, the vehicle runs as before.

## What it works out

- **Governor.** The master controller sets the revolutions (`WWList`, as before). The governor moves the rack by how far
  the engine is under them, its compensation takes up the rest of the error; it doesn't run on while the rack lags behind
  or sits at its stop, so the engine doesn't overshoot.
- **Smoke limiter** (the boost protection of the governor). With the table of the governor's papers (`BoostProtection`)
  the rack may go only as far as the table gives for the boost; over its last boost the protection lets the rack go.
  Without it, the rack may give only as much fuel as the charge air burns at `LambdaLimit` times the stoichiometric
  ratio. Held back, the engine keeps its revolutions and gives less moment.
- **Charge air.** The cylinders take in their swept volume every second revolution at the density of the charge air: the
  ambient air compressed to the boost, heated by the compressor (no charge air cooler).
- **Turbocharger.** It runs up to a boost in proportion to the fuel burnt, the nominal boost at the nominal fuel, with the
  time constant `TurboLag` (half of it running down). Notched up quickly, the engine burns more fuel than the lagging boost
  gives air for: the limiter holds it back to `LambdaLimit`, and between that and a ratio of 2 the exhaust is sooty.
- **Moments on the crankshaft.** The fuel's heat at the indicated efficiency (less short of air), less the friction (more
  with cold, thick oil), the main generator (its power over its efficiency), the auxiliaries (with the square of the
  revolutions) and, while starting, the starter. The indicated efficiency is worked out so that the engine gives its
  nominal power at its nominal fuel consumption and boost.
- **Load regulator.** It turns the excitation of the main generator down while the governor asks for more fuel than the
  engine is to burn for the power of the controller position at its revolutions, and up while it asks for less. So the
  generator takes the load only as the engine runs up, and less of it while the limiter holds the rack back.
- **Oil.** The pump driven by the engine gives its pressure by the revolutions and the viscosity of the oil (thicker
  cold); short of oil it draws air. The pressure switch stops the running engine under `OilTripPressure`, the engine
  starts only over `OilStartPressure`; the engine burns its oil by its work.
- **Overspeed.** Over `OverspeedRPM` the safety switch cuts the fuel until it's set back.
- **Emergency idling.** The alerter braking, the cooling water over `WaterMaxTemperature` or the overcurrent relay set the
  engine to idling with the generator unloaded, as the low brake pipe pressure does on every diesel-electric (the emergency
  contactor PRACA-BIEG JAŁOWY of the ST43, part 1 p. 22 and 63).

The model has no random parts: the same steps give the same engine on every machine.

## The section

The engine is fitted when the section gives `Cylinders`, `Bore`, `Stroke`, `Power`, `RPM`, `IdleRPM` and
`FuelConsumption`; the other keys are optional, their defaults in brackets.

| key | unit | meaning |
| --- | --- | --- |
| `Cylinders` | | number of cylinders |
| `Bore`, `Stroke` | mm | of a cylinder |
| `Power` | kW | at the crankshaft at the nominal revolutions |
| `RPM`, `IdleRPM` | rpm | nominal, idling |
| `OverspeedRPM` | rpm | the safety switch trips over it; none if not given |
| `FuelConsumption` | g/kWh | specific, at the nominal power |
| `Boost` | bar | of the charge air over the atmosphere at the nominal power |
| `ExhaustTemperature` | °C | before the turbine at the nominal power (450); past the turbine 0.85 of it absolute (estimated) |
| `AuxiliaryPower` | kW | the auxiliaries take from the engine at the nominal revolutions |
| `GeneratorEfficiency` | | of the main generator (0.93) |
| `ShaftInertia` | kg m² | of the engine and the generator, at the crankshaft (1000) |
| `TurboLag` | s | the time constant of the turbocharger (2.5) |
| `LambdaLimit` | | the least air to fuel ratio over the stoichiometric one the limiter allows (1.6), without `BoostProtection` |
| `BoostProtection` | bar:indicator\|... | the boost protection of the governor: the boost and the most of the power indicator of the governor it lets the rack go to, the boost rising |
| `RackZero`, `RackNominal` | | the power indicator of the governor with no fuel and at the fill of the nominal power, the scale of `BoostProtection` |
| `BoostProtectionHysteresis` | | the boost protection follows a falling boost only this much of the power indicator behind its table (0) |
| `GovernorOilPressure` | MPa | the governor moves the rack only with oil of this pressure from the engine's circuit, unless the auxiliary oil pump feeds it; without it the fuel is shut (0, always oil) |
| `FrictionShare` | | of the nominal moment lost to friction at the nominal revolutions (0.08) |
| `StarterMoment` | N m | of the generator turning the engine from rest; worked out if not given |
| `OilPressure`, `OilIdlePressure` | MPa | of the pump driven by the engine at the nominal and idle revolutions, oil at 70 °C; without them the oil is as before |
| `OilTripPressure` | MPa | the pressure switch stops the running engine under it |
| `OilStartPressure` | MPa | the engine starts only over it (instead of `OilMinPressure`) |
| `OilCapacity`, `OilMinimum` | l | of the sump; the pump draws air under the minimum (60 % of the capacity) |
| `OilConsumption` | g/kWh | burnt at the nominal power |
| `OilReliefPressure` | MPa | the relief valve lets the oil back to the sump over it (a little over `OilPressure`) |
| `OilIdleTemperature` | °C | the oil thermostat sets the engine to idling over it, and lets it work again 4 K under (estimated); none |
| `StartTemperature` | °C | the cooling water the engine fires at at once; colder, the starter has to turn it a while first (see below); none |
| `StartRack` | | the starting dose of the governor, of the fill at the nominal power: until the engine first runs up to 90 % of its idle revolutions the rack may go this far past the boost protection (none). The first firings at the speed of the starter burn little of it: all of it leaves white up to 0.15 of the idle revolutions, none from 0.75 (`StartUnburnt()`, estimated, thick white smoke with `gfx.smoke.exhaust`), so the exhaust goes from white through grey to black near idle. The ST43 `1.0` (estimated): about 3 s of white, 1 s of black (soot about 0.65) at 220-300 rpm, then it settles at idle without overshooting |
| `Wear` | 0-1 | of the engine, 0 new (default) .. 1 worn out (estimated): the rings let the oil past, up to 21 times as much burnt and more of it at light load, and up to 30 % of the work of the pistons out; the bearings up to 60 % of the oil pressure. Worn out the ST43 gives 1045 kW at the shaft, burns 26 kg/h of oil at idle, more than its fuel, and holds 0.09 MPa there, just over its pressure switch |
| `Turbo` | yes/no | `no`: the turbocharger is dead (yes). The engine breathes the air around, and the boost protection holds the rack back to it: the ST43 gives about 1060 kW at the shaft at 690 rpm, smoking all the time it is loaded |
| `OilGrade` | | SAE30 (the papers' oil, default), SAE40, SAE50, 0W20, 5W30, 5W40, 10W30, 10W40, 10W60, 15W40, 20W50: the viscosity, by the Walther equation from typical values at 40 and 100 °C, sets the oil pressure and the friction |

## ST43

From *Lokomotywy spalinowe serii ST43*, J. Gronowicz, J. Obremski, WKŁ 1975, 3rd edition:

```
DieselModel: Cylinders=12 Bore=280 Stroke=360 Power=1545 RPM=750 IdleRPM=350 OverspeedRPM=885 FuelConsumption=235.2 Boost=1.08 ExhaustTemperature=600 AuxiliaryPower=103 OilPressure=0.373 OilIdlePressure=0.226 OilTripPressure=0.083 OilStartPressure=0.113 OilCapacity=840 OilConsumption=2.7 OilReliefPressure=0.373 OilIdleTemperature=89 StartTemperature=40 BoostProtection=0.06:4.0|0.1:4.6|0.18:4.9|0.25:5.25|0.34:5.7|0.44:6.05|0.56:6.45|0.67:6.85|0.77:7.25|0.88:7.65|1.02:8.0 RackZero=0.5 RackNominal=8.2
```

The papers since the first edition of these notes:

- D. Bonta, *Locomotiva diesel electrică 060-DA de 2100 CP*, ASAB 2003: the boost protection (fig. 11.19, p. 253, read
  off the figure: the boost in m of water, taken as 0.1 bar a metre) against the power indicator of the governor (S_R), 8.1
  to 8.3 at the nominal power with at least 0.9 kG/cm² of boost (p. 255-256); the turbocharger LAG 46-20 (p. 224):
  10 300 to 14 200 rpm, 15 000 at most, 13 000 m³/h of air, 600 °C before the turbine, 760 kg; the governor lets the
  revolutions rise to 814 rpm at most when the load goes, the overspeed switch 890 ± 10 rpm (p. 249, 257); no flywheel,
  the rotor of the main generator is one (p. 149); the cooling water warmed to 40 °C at least before starting, colder
  starts wear the cylinders (p. 214); the fan of the radiator on its hydrostatic drive (p. 210-214).
- The injection pumps (Gronowicz, Obremski, p. 218): 3, 5, 7 and 9.5 of the rack give 0.56, 1.06, 1.46 and 2.0 cm³ a stroke, about 0.5 of
  the indicator with no fuel (`RackZero`); the governor's 8.2 (`RackNominal`) gives about 1.7 cm³, the nominal power.
- Gronowicz, Obremski (the photographed pages): the relief valve of the oil opens at 3.8 kG/cm², the oil thermostat sets the engine to idling at 89 °C,
  the cooling water thermostat at 92 °C; 475 °C of exhaust past the turbine.
- ICL manual (Softronic, 2010): 0.2 to 0.4 kg/min of fuel at idle, 5.6 to 6.2 at full load, 165 to 175 g/KMh.
- The governor gets its oil from the auxiliary oil pump, which runs on with the engine, or from the engine's own circuit
  through a valve opening at 1.8 kgf/cm² (`GovernorOilPressure=0.177`, Bonta p. 186-189). The simulator stops the auxiliary
  pump once the line breaker closes, so the model counts it as running with the engine while the low voltage is up and
  the pump isn't cut out.
- The boost protection lets a falling boost go 0.7 of the indicator (fig. 11.19, `BoostProtectionHysteresis=0.7`).
- The papers give no mass nor inertia of the main generator GCE 1100/10, the flywheel of the engine (Bonta p. 149);
  `ShaftInertia` stays estimated: DC main generators of 1200 to 1350 kW have about 400 to 600 kg m² (GD² 1.6 to 2.4 t m²),
  1.44² times that at the crankshaft, 830 to 1250 kg m²; the default 1000 lies in it.
- A cold engine fires after a while on the starter (estimated: about 10 s at 35 °C of water, 30 s at 25 °C, 90 s at 5 °C,
  over 3 minutes at -5 °C, never much colder); the thermostat flags of a fluid too cold (WaterMinTemperature and the like)
  don't hold its start, only those of one too hot do.

- p. 28: Sulzer 12LDA28 (12LDS28B from engine no. 730, loco no. 156): 12 cylinders in two rows, 280 × 360 mm, 2100 KM at
  750 rpm, idling 350 rpm, 1.1 kG/cm² of boost at most, about 475 °C of exhaust, 173 g/KMh of fuel, at most 2 g/KMh of oil.
- p. 31-32, 102: two crankshafts, one a row, geared to the main generator 1 : 1.44 (1080 rpm at 750 rpm). The rows fire in
  turn (p1-L6-p5-L2-p3-L4-p6-L1-p2-L5-p4-L3), each crankshaft with its throws at 120°.
- p. 59-65: the governor, the excitation regulator (contacts 0 to 40), the boost protection.
- p. 89-93: the turbocharger, one stage each, the turbine casing water cooled; no charge air cooler is described.
- p. 70-78: oil 3.8 ± 0.3 kG/cm² at 750 rpm and 2.3 at idle with the oil at 70 °C, the pressure switch at 0.85, a start
  needs 1.15, 840 l in all.
- p. 109: 1350 kW at the generator's terminals at 1960 KM of the engine, 140 KM going to the auxiliaries.
- Table 12-1 (part 2): the centrifugal safety switch at 885 rpm; black exhaust from overload, the injection pumps or the
  governor; blue-white from a cold engine or oil burnt past worn scraper rings.

The papers give no figures for the inertia of the engine with the generator, the speed of the turbocharger, its boost at
part load or the setting of the boost protection: those keep the estimated defaults above.

## The exhaust (`gfx.smoke.exhaust`)

With `gfx.smoke.exhaust yes` in `eu07.ini` (off by default) the smoke of a vehicle with the model moves as exhaust
(`smoke_source::plume()`, on the cpu and in `particles_smoke_simulate.comp`):

- a particle leaves the stack with the velocity of its vehicle and the launch of its `smokesource_*.txt`, scaled from 1 at
  idle to 5 at the nominal flow of the exhaust;
- the drag of the air takes all of its velocity towards the wind, 1 - exp(-1.2 t) of the difference (estimated), in place
  of the old damping of the vertical velocity and the drift of 0.1 x age x wind;
- the hot gas rises: g (T - T_air) / T at the stack, fading by exp(-age) as it mixes (estimated). T is the
  exhaust past the turbine at a full rack, a third as much over the air at idle, in between with the rack;
- each particle keeps the soot, the white and the blue it was born with (`plume_color()`, the same in the shaders): a light
  grey haze (#9A9C9E) when the engine burns cleanly, brown-black (#2E2A26) as it soots. The exhaust is seen clear from an air
  to fuel ratio of 2.5, so that the old engine leaves a light haze at its nominal power (about 0.1 of the soot), and black at
  1.2 and under (estimated);
- the white (#D8D8D4) of a cold engine, the fuel it doesn't burn all of: from the oil at 50 °C to all of it at 10 °C, 0.3 of
  that at a full rack; the blue (#A6B5CC) of the oil burnt with the fuel, from 5 % of it to all of it at 25 % (a new engine
  burns 1-3 %). The light smoke takes their hues weighted by the two, the soot covers it, and it is as thick as 0.6 of the
  soot; the clean haze is thinner than before. Estimated.

Off, the smoke moves and looks as before.
- The faults from their causes and the fuel consumption of the engine are still those of the `Engine:` section.
- A snapshot of the simulation doesn't keep the state of the model (rack, boost, excitation): a restored train runs its
  engine up again from idle.

## The fan of the radiator

With `WaterCoolingRange` (and `WaterAuxCoolingRange`) in the `Engine:` section a thermostat runs the fan of the circuit up
with its water over that many degrees from `WaterCoolingTemperature`, in place of the fan being on or off. With
`WaterShutters` the shutters open first: on the hydrostatic drive of the ST43 (Bonta 2003, p. 209-214; Gronowicz,
Obremski p. 87-88: the shutters open from about 1 to 3 kG/cm²) the thermostat
lets the oil to the fan and the shutters between 60 and 70 °C, the shutters' cylinder moves from 0.7 to 2.7 kgf/cm² and the
fan takes about 125 kgf/cm² at its full speed; the pressure rising with the square of the fan speed, the shutters are
open at 0.15 of it (estimated). The fan runs as fast as `WaterCoolingFanSpeed` gives at the full share. For the ST43:
`WaterCoolingTemperature=60 WaterCoolingRange=10 WaterShutters=yes`. Without the range the fan works as before.

## The fuel tanks

Keys of the `Engine:` section of a diesel-electric (`physics/components/fueltank.h`); without `FuelCapacity` the vehicle has no
tank and never runs dry, as before.

| key | unit | meaning |
| --- | --- | --- |
| `FuelCapacity` | l | of the main tank, full as the vehicle is placed |
| `FuelAuxCapacity` | l | of the auxiliary (service) tank: the transfer pump, running with the fuel pump of the engine, keeps it full from the main one, and the engine and the heater draw from it (none: they draw from the main one) |
| `FuelTransfer` | l/h | of the transfer pump (1000, estimated) |
| `HeaterFuel` | l/h | a fuel-fired water heater burns this while its burner is on, and doesn't light with the tanks empty (none) |

The engine burns what the `DieselModel:` section works out (`FuelFlow()`), and the old counters of the engine show it. Empty,
the engine stops (logged) and doesn't start again. The ST43: `FuelCapacity=4090 FuelAuxCapacity=240 HeaterFuel=5.5`
(Gronowicz, Obremski; filled to 3600-3800 l in service, the simulator starts with it full). Standing with the engine off the
Vapor empties the auxiliary tank in about 44 hours. A snapshot keeps both tanks (`fuelmain`, `fuelaux`).

The scenery sets the engine and the fuel of a vehicle with the `D` parameter after its coupling, as `B` the brakes and
`TA` the temperatures: `W` the wear of the engine and `F` the fuel in the main tank, each in per cent, as `3.DW50F60` (or
`3.DW50.DF60`); the auxiliary tank stays full. Left out, the engine is as `Wear=` gives it and the tanks are full.

In the `.mmd` (`models:` section):

- `animfuelgauge: <submodel> <x|y|z> <empty> <full>`: the float gauge of the main tank, its needle turned about its local axis
  from the angle [deg] of an empty tank to that of a full one, linearly with the fuel in it (the auxiliary tank isn't
  shown). The ST43's model has no such submodel yet.
- `heatersmoke: <template> <x> <y> <z>`: the stack of the fuel-fired heater, a smoke source of the template
  (`data/<template>.txt`) at the place on the vehicle [m] (x to the left, y up, z to the front, as the smoke sources of the
  model). It smokes at the steady rate of the template while the burner burns, whatever the engine does. The ST43 for now
  `heatersmoke: smokesource_vapor 0.55 4.25 -3.0`, the engine's stack mirrored across the vehicle (the real place unknown).

## The heater of the water

The water heater of the `Engine:` section burns out when it works without the water pump of the vehicle, as an electric
heater would. The ST43 has a fuel-fired boiler instead (Vapor, 31 500 kcal/h, 5.5 l/h of fuel, Gronowicz, Obremski p. 96-101):
its own pump (2200 l/h) runs with it, and its thermostats switch the burner off at 45 °C of water and on again at 35 °C.

| key | unit | meaning |
| --- | --- | --- |
| `HeaterOwnPump` | yes/no | the heater has a water pump of its own: it circulates the water itself, needs no water pump of the vehicle and doesn't burn out without one; its burner is switched by `HeaterMinTemperature` and `HeaterMaxTemperature` alone (no) |
| `HeaterPower` | | the heat the heater gives the water, in the units of the cooling model (1000) |

The old cooling model loses its heat much faster than a standing locomotive with its shutters closed would (about 6 a
kelvin over the air); `HeatLoss` below makes it real, and `HeaterPower` the heat of the boiler. The default 1000 heats
from 25 to 40 °C in about 3 minutes.

With `HeatLoss=` (kW/K) the water circuits lose that much to the air standing, shutters shut and fans still, in place of
the old constants (about 5); the fans and the run of the vehicle cool as before. For the ST43 0.3 and `HeatKFE=0.2` for
the engine block (estimated: the boiler of 37 kW keeps the standing engine warm in frost), with the real `HeaterPower=36.6`:
from 25 to 40 °C in about 3 hours at 0 °C, from 0 °C in about 7, and from 80 to 40 °C cooling in about 6 hours. `physics.heaterpower`
in `eu07.ini` multiplies the heat of every heater (1).

## The blowers of the traction motors of the ST43

The ST43 has one switch for the blowers of both bogies (45c in each cab, DTR part 2, 9.9.1, fig. 9-8). `Switches: MotorBlowers=Common` makes
`MotorBlowersSwitch()` and `MotorBlowersSwitchOff()` of either end work both: the cab's `motorblowersfront_sw:` (Shift+N) and
`motorblowersrear_sw:` (Shift+M) each switch both, and the driver aid and the AI cue one step, "Switch on motor blowers"
(new, its Polish text "Włącz wentylatory silników trakcyjnych" goes to `lang/pl.po` of the SVN). With `MotorBlowersStart=Manual`
the blowers run only switched on; without them `EmergencyContactor: Blowers=Yes` holds the engine at idling. The lamp
101.1 of the desk (a blower standing, the pressure switch in its duct) is `i-motorblowersoff:`, lit with the low voltage
on while a blower doesn't run; `i-motorblowers:` lights with both running, as before.
