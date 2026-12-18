#include "stdafx.h"
#include "doctest.h"

#include "simulation/vices.h"

#include <algorithm>

// the vodka of the driver: the bottle and the glass, the alcohol absorbed and burnt, the effects growing with it

TEST_CASE("vices: the glass is poured from the bottle and drunk") {
	vices::bottle bottle;
	CHECK_FALSE(bottle.glass_full());
	CHECK(bottle.drink() == doctest::Approx(0.0));
	CHECK(bottle.pour());
	CHECK_FALSE(bottle.pour()); // full already
	CHECK(bottle.left() == doctest::Approx(vices::kBottleMl - vices::kShotMl));
	CHECK(bottle.drink() == doctest::Approx(vices::kShotMl));
	CHECK_FALSE(bottle.glass_full());
	// the bottle runs out
	for (int k = 0; k < 20; ++k) {
		bottle.pour();
		bottle.drink();
	}
	CHECK(bottle.left() == doctest::Approx(0.0));
	CHECK_FALSE(bottle.pour());
	bottle.refill();
	CHECK(bottle.pour());
}

TEST_CASE("vices: a shot gets into the blood slowly and is burnt off") {
	vices::alcohol body;
	body.drink(vices::kShotMl);
	CHECK(body.promille() == doctest::Approx(0.0));
	// a quarter of an hour: half of it in the blood
	body.update(vices::kAbsorptionHalfLife);
	auto const quarter{body.promille()};
	CHECK(quarter > 0.1);
	CHECK(quarter < 0.2);
	// after two hours all of it absorbed, part burnt
	for (int k = 0; k < 120; ++k) {
		body.update(60.0);
	}
	CHECK(body.stomach() < 0.05);
	CHECK(body.promille() < quarter + 0.15);
	// a day later nothing is left, and it never goes below zero
	for (int k = 0; k < 24; ++k) {
		body.update(3600.0);
	}
	CHECK(body.promille() == doctest::Approx(0.0));
}

TEST_CASE("vices: half a litre is about two and a half promille at most") {
	vices::alcohol body;
	body.drink(vices::kBottleMl);
	double highest{0.0};
	for (int k = 0; k < 240; ++k) {
		body.update(30.0);
		highest = std::max(highest, body.promille());
	}
	CHECK(highest > 2.0);
	CHECK(highest < 3.0);
}

TEST_CASE("vices: no effects sober, they grow and stop growing") {
	auto const sober{vices::effects_at(0.0, 12.3)};
	CHECK(sober.roll == doctest::Approx(0.0));
	CHECK(sober.pitch == doctest::Approx(0.0));
	CHECK(sober.blur == doctest::Approx(1.0));
	CHECK(sober.delay == doctest::Approx(0.0));
	CHECK(vices::command_delay(0.0, 0.7) == doctest::Approx(0.0));
	CHECK(vices::hiccup_rate(0.3) == doctest::Approx(0.0));
	auto const one{vices::effects_at(1.0, 0.0)};
	auto const three{vices::effects_at(3.0, 0.0)};
	auto const five{vices::effects_at(5.0, 0.0)};
	CHECK(one.delay < three.delay);
	CHECK(three.delay == doctest::Approx(five.delay));
	CHECK(one.blur < three.blur);
	CHECK(vices::command_delay(2.0, 1.0) > vices::command_delay(2.0, 0.0));
	CHECK(vices::hiccup_rate(3.0) > vices::hiccup_rate(1.0));
}
