#include <stdexcept>
#include <vector>
#include "catch.hpp"
#include "Event.h"
#include "QuantUtils.h"

using namespace MidiScore;

TEST_CASE("QuantiseOneEvent quantises start and duration for TimeVal grids", "[quant][event]") {
    constexpr int tpq = 480;

    SECTION("snaps start and duration to straight grid when allowTriplets is false") {
        Event note{};
        note.m_unquantisedStart = 15;       // Near 16th note (120) on SEMIQUAVER grid
        note.m_unquantisedDuration = 115;   // Near 16th note (120)

        const bool ok = QuantiseOneEvent(note, tpq, TimeVal::SEMIQUAVER, false, true);

        REQUIRE(ok);
        REQUIRE(note.m_start == 0);
        REQUIRE(note.m_duration == 120);
        // Unquantised source fields remain unchanged
        REQUIRE(note.m_unquantisedStart == 15);
        REQUIRE(note.m_unquantisedDuration == 115);
    }

    SECTION("allows triplet steps when allowTriplets is true") {
        Event note{};
        note.m_unquantisedStart = 162;      // Close to 2 * 80 = 160 (16th triplet)
        note.m_unquantisedDuration = 155;   // Close to 2 * 80 = 160 (16th triplet)

        const bool ok = QuantiseOneEvent(note, tpq, TimeVal::SEMIQUAVER, true, true);

        REQUIRE(ok);
        REQUIRE(note.m_start == 160);
        REQUIRE(note.m_duration == 160);
    }

    SECTION("enforces minimum duration of 1 grid step when quantiseDuration is true") {
        Event note{};
        note.m_unquantisedStart = 235;      // Near 240 (eighth note / two 16ths)
        note.m_unquantisedDuration = 10;    // Very short; min_multiple = 1 prevents 0-tick duration

        const bool ok = QuantiseOneEvent(note, tpq, TimeVal::SEMIQUAVER, false, true);

        REQUIRE(ok);
        REQUIRE(note.m_start == 240);
        REQUIRE(note.m_duration == 120);
    }

    SECTION("preserves duration (clamped to at least 1 tick) when quantiseDuration is false") {
        Event note{};
        note.m_unquantisedStart = 235;
        note.m_unquantisedDuration = 173;

        REQUIRE(QuantiseOneEvent(note, tpq, TimeVal::SEMIQUAVER, false, false));
        REQUIRE(note.m_start == 240);
        REQUIRE(note.m_duration == 173);

        Event zero_dur{};
        zero_dur.m_unquantisedStart = 0;
        zero_dur.m_unquantisedDuration = 0;

        REQUIRE(QuantiseOneEvent(zero_dur, tpq, TimeVal::SEMIQUAVER, false, false));
        REQUIRE(zero_dur.m_duration == 1);
    }

    SECTION("maps TimeVal subdivisions from SEMIBREVE through QQQ") {
        // With tpq = 480:
        // CROTCHET (subdivision 4)  -> straight step 480
        // QUAVER (subdivision 8)    -> straight step 240
        // QQQ (subdivision 32)      -> straight step 60
        Event crotchet_note{};
        crotchet_note.m_unquantisedStart = 470;
        crotchet_note.m_unquantisedDuration = 475;
        REQUIRE(QuantiseOneEvent(crotchet_note, tpq, TimeVal::CROTCHET, false, true));
        REQUIRE(crotchet_note.m_start == 480);
        REQUIRE(crotchet_note.m_duration == 480);

        Event qqq_note{};
        qqq_note.m_unquantisedStart = 58;
        qqq_note.m_unquantisedDuration = 25; // Closer to 1 * 60 = 60 than 0 with min_multiple = 1
        REQUIRE(QuantiseOneEvent(qqq_note, tpq, TimeVal::QQQ, false, true));
        REQUIRE(qqq_note.m_start == 60);
        REQUIRE(qqq_note.m_duration == 60);
    }

    SECTION("Returns false on unsupported TimeVal returning subdivision 0") {
        Event note{};
        note.m_unquantisedStart = 100;
        note.m_unquantisedDuration = 100;

        const auto invalid_tv = static_cast<TimeVal>(-1);
        REQUIRE( QuantiseOneEvent(note, tpq, invalid_tv, false, true) == false);
    }
}

TEST_CASE("build_grid_steps builds straight and optional triplet step sizes", "[quant][grid]") {
    SECTION("disallows triplets by default / when false") {
        const auto steps = build_grid_steps(480, 16, false);

        REQUIRE(steps.size() == 1);
        REQUIRE(steps[0] == Approx(120.0));
    }

    SECTION("includes triplet step when allow_triplets is true") {
        const auto steps = build_grid_steps(480, 16, true);

        REQUIRE(steps.size() == 2);
        // Sorted ascending: 16th triplet (80.0) before straight 16th (120.0).
        REQUIRE(steps[0] == Approx(80.0));
        REQUIRE(steps[1] == Approx(120.0));
    }

    SECTION("throws on non-positive tpq or subdivision") {
        REQUIRE_THROWS_AS(build_grid_steps(0, 16, false), std::invalid_argument);
        REQUIRE_THROWS_AS(build_grid_steps(480, 0, true), std::invalid_argument);
        REQUIRE_THROWS_AS(build_grid_steps(-480, 16, false), std::invalid_argument);
    }
}

TEST_CASE("snap_to_step snaps values to nearest multiple with minimum floor", "[quant][snap]") {
    constexpr double step_16th = 120.0;

    SECTION("snaps to nearest step around grid boundaries") {
        REQUIRE(snap_to_step(0.0, step_16th, 0) == 0);
        REQUIRE(snap_to_step(59.0, step_16th, 0) == 0);
        REQUIRE(snap_to_step(61.0, step_16th, 0) == 120);
        REQUIRE(snap_to_step(150.0, step_16th, 0) == 120);
    }

    SECTION("enforces min_multiple for durations") {
        // Raw duration 20 ticks is closer to 0 (multiple 0), but min_multiple = 1 forces 120.
        REQUIRE(snap_to_step(20.0, step_16th, 1) == 120);
        REQUIRE(snap_to_step(200.0, step_16th, 1) == 240);
    }
}

TEST_CASE("best_snap_for_value chooses closest candidate across grid steps", "[quant][best_snap]") {
    // Grid steps for tpq=480, subdivision=16 with triplets: 80.0 (triplet) and 120.0 (straight).
    const std::vector<double> steps{80.0, 120.0};

    SECTION("prefers triplet grid when closer") {
        // 162 is closer to 2 * 80 = 160 (error 2) than 1 * 120 = 120 (error 42) or 2 * 120 = 240 (error 78).
        REQUIRE(best_snap_for_value(162, steps, 0) == 160);
    }

    SECTION("prefers straight grid when closer") {
        // 235 is closer to 2 * 120 = 240 (error 5) than 3 * 80 = 240 vs 2 * 80 = 160 (error 75).
        // Test 118: closest to 120 (error 2) vs 80 (error 38) or 160 (error 42).
        REQUIRE(best_snap_for_value(118, steps, 0) == 120);
    }

    SECTION("respects min_multiple on all candidate steps") {
        // Small duration 10 with min_multiple=1 evaluates 1*80=80 and 1*120=120; 80 is closer.
        REQUIRE(best_snap_for_value(10, steps, 1) == 80);
    }
}

