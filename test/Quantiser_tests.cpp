#include "catch.hpp"
#include "Event.h"
#include "Quantiser.h"
#include "Utils.h"

using namespace MidiScore;

/*
// Create one note event 
static Event n(int pitch, int start, int duration, int tpq) 
{
  Event e;
  e.m_type = EventType::NOTE;
  e.m_pitch = pitch;
  e.m_unquantisedStart = start;
  e.m_start = start; 
  e.m_unquantisedDuration = duration;
  e.m_duration = duration;
  e.m_end = start + duration;
  e.SetTimeVal(tpq);
  return e;
}
*/

TEST_CASE("Quantise duration", "[Quantiser]")
{
  // Quantise duration, which must be the given resolution at least.
  // Quantising gets rid of weird durations, like SetTimeVal, but
  //  with a selectable resolution, rather than getting the closest,
  //  smallest value.
  
  const int pitch = 60; // not important
  const int tpq = 64;

  SECTION("MonoQuantiser")
  {
    // n(int pitch, int start, int duration, int tpq) 
    auto e = n(pitch, 73, 7, tpq);
    REQUIRE(e.m_unquantisedStart == 73); 
    REQUIRE(e.m_start == 73); 
    REQUIRE(e.m_unquantisedDuration == 7);
    REQUIRE(e.m_duration == 8); // SetTimeVal quantised it to QQQ

    const bool NO_TRIPLETS = false;
    MonoQuantiser q(TimeVal::CROTCHET, NO_TRIPLETS);
    q.QuantiseStartDuration(tpq, e); // we quantise both start and dur.

    // Duration can't be smaller than quantisation resolution, because
    //  it would be zero.
    REQUIRE(e.m_duration == 64); 
  }
}

TEST_CASE("Quantise start time", "[Quantiser]")
{
  // Quantise event start times with different quant resolutions

  const int pitch = 60; // not important
  const int duration = 1; // not important
  const int tpq = 64;

  SECTION("MonoQuantiser - round down")
  {
    auto e = n(pitch, 73, duration, tpq);

    const bool NO_TRIPLETS = false;
    MonoQuantiser q(TimeVal::CROTCHET, NO_TRIPLETS);
    q.QuantiseStartDuration(tpq, e);

    REQUIRE(e.m_unquantisedStart == 73);
    REQUIRE(e.m_start == 64);

    // It's ok to repeatedly call Quantise on the same event, because
    //  we retain the unquantised start.
    REQUIRE(e.m_unquantisedStart == 73);
    
    MonoQuantiser q2(TimeVal::QQQ, NO_TRIPLETS);
    // QQQ duration is 8/64 ticks

    q2.QuantiseStartDuration(tpq, e);
    REQUIRE(e.m_start == 72);
  }

  // Check that a start time just under a multiple gets rounded up:
  //  71 should be quantised to 72, not 64.
  SECTION("MonoQuantiser - round up")
  {
    auto e = n(pitch, 71, duration, tpq);

    const bool NO_TRIPLETS = false;
    MonoQuantiser q(TimeVal::QQQ, NO_TRIPLETS);
    q.QuantiseStartDuration(tpq, e);
    REQUIRE(e.m_start == 72);

    // Quantise to semiquaver, now lower time is closer
    MonoQuantiser q2(TimeVal::SEMIQUAVER, NO_TRIPLETS);
    q2.QuantiseStartDuration(tpq, e);
    REQUIRE(e.m_start == 64);
  }
}

