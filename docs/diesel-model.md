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
- **Smoke limiter** (the boost protection of the governor). The rack may give only as much fuel as the charge air burns
  at `LambdaLimit` times the stoichiometric ratio. Held back, the engine keeps its revolutions and gives less moment.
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
| `ExhaustTemperature` | °C | before the turbine at the nominal power (450) |
| `AuxiliaryPower` | kW | the auxiliaries take from the engine at the nominal revolutions |
| `GeneratorEfficiency` | | of the main generator (0.93) |
| `ShaftInertia` | kg m² | of the engine and the generator, at the crankshaft (1000) |
| `TurboLag` | s | the time constant of the turbocharger (2.5) |
| `LambdaLimit` | | the least air to fuel ratio over the stoichiometric one the limiter allows (1.6) |
| `FrictionShare` | | of the nominal moment lost to friction at the nominal revolutions (0.08) |
| `StarterMoment` | N m | of the generator turning the engine from rest; worked out if not given |
| `OilPressure`, `OilIdlePressure` | MPa | of the pump driven by the engine at the nominal and idle revolutions, oil at 70 °C; without them the oil is as before |
| `OilTripPressure` | MPa | the pressure switch stops the running engine under it |
| `OilStartPressure` | MPa | the engine starts only over it (instead of `OilMinPressure`) |
| `OilCapacity`, `OilMinimum` | l | of the sump; the pump draws air under the minimum (60 % of the capacity) |
| `OilConsumption` | g/kWh | burnt at the nominal power |
| `Wear` | 0-1 | of the engine, 0 new (default) .. 1 worn out (estimated): the rings let the oil past, up to 21 times as much burnt and more of it at light load, and up to 30 % of the work of the pistons out; the bearings up to 60 % of the oil pressure. Worn out the ST43 gives 1045 kW at the shaft, burns 26 kg/h of oil at idle, more than its fuel, and holds 0.09 MPa there, just over its pressure switch |
| `Turbo` | yes/no | `no`: the turbocharger is dead (yes). The engine breathes the air around, and the boost protection holds the rack back to it: the ST43 gives about 1060 kW at the shaft at 690 rpm, smoking all the time it is loaded |
| `OilGrade` | | SAE30 (the papers' oil, default), SAE40, SAE50, 0W20, 5W30, 5W40, 10W30, 10W40, 10W60, 15W40, 20W50: the viscosity, by the Walther equation from typical values at 40 and 100 °C, sets the oil pressure and the friction |

## ST43

From *Lokomotywy spalinowe serii ST43*, J. Gronowicz, J. Obremski, WKŁ 1975, 3rd edition:

```
DieselModel: Cylinders=12 Bore=280 Stroke=360 Power=1545 RPM=750 IdleRPM=350 OverspeedRPM=885 FuelConsumption=235.2 Boost=1.08 ExhaustTemperature=475 AuxiliaryPower=103 OilPressure=0.373 OilIdlePressure=0.226 OilTripPressure=0.083 OilStartPressure=0.113 OilCapacity=840 OilConsumption=2.7
```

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
  `ExhaustTemperature` at a full rack, a third as much over the air at idle, in between with the rack;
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
