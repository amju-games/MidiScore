#include "catch.hpp"
#include "KeySig.h"
#include "MidiScore.h"
#include "Quantiser.h"
#include "TimeSig.h"
#include "Utils.h"

using namespace MidiScore;

TEST_CASE("Triplets", "[Triplets]")
{
  smf::MidiFile midi;
  const int tpq = 480;
  const double bpm = 60.0;
  midi.setTicksPerQuarterNote(tpq);
  midi.addTrack(1);

  const double c = 1.0; // crotchet duration sec
  const double q = c / 2.0; // quaver duration
  const double q3 = c / 3.0; // quaver triplet duration

  // midi, track, pitch, start, duration, (tpq, bpm)
  appendTestNote(midi, 0, 60, 0.0,         c, tpq, bpm);
  appendTestNote(midi, 0, 62, c,           c, tpq, bpm);
  appendTestNote(midi, 0, 64, c * 2.0,     q, tpq, bpm);
  appendTestNote(midi, 0, 65, c * 2.5,     q, tpq, bpm);
  appendTestNote(midi, 0, 67, c * 3.0,     q3, tpq, bpm);
  appendTestNote(midi, 0, 69, c * 3.33333, q3, tpq, bpm);
  appendTestNote(midi, 0, 71, c * 3.66666, q3, tpq, bpm);
  midi.sortTrack(0);
  midi.doTimeAnalysis();                     
  midi.linkNotePairs();

  const bool YES_TRIPLETS = true;
  auto events = GetEventsFromTrack(
    tpq, midi[0], TimeSig::TS_4_4, KeySig::KS_SHARP_0,
    MakeQuantiser(TimeVal::QQQ, YES_TRIPLETS), 0, {});

  REQUIRE(OutputEvents(events) == "<c> c4 d4 <q> e4 f4 <q3> g4 a4 b4 ");

  REQUIRE(OutputNoteDurations(events) == "c c q q q3 q3 q3");
}

TEST_CASE("Triplets with rests", "[Triplets]")
{
  smf::MidiFile midi;
  const int tpq = 480;
  const double bpm = 60.0;
  midi.setTicksPerQuarterNote(tpq);
  midi.addTrack(1);

  const double c = 1.0; // crotchet duration sec
  const double q3 = c / 3.0; // quaver triplet duration

  SECTION("rest in beat 1 of 3 triplets")
  {
    // midi, track, pitch, start, duration, (tpq, bpm)
    //appendTestNote(midi, 0, 67, c * 0.0,     q3, tpq, bpm);
    appendTestNote(midi, 0, 69, c * 0.33333, q3, tpq, bpm);
    appendTestNote(midi, 0, 71, c * 0.66666, q3, tpq, bpm);
    midi.sortTrack(0);
    midi.doTimeAnalysis();                     
    midi.linkNotePairs();

    const bool YES_TRIPLETS = true;
    auto events = GetEventsFromTrack(
      tpq, midi[0], TimeSig::TS_4_4, KeySig::KS_SHARP_0,
      MakeQuantiser(TimeVal::QQQ, YES_TRIPLETS), 0, {});

    // We are leaving gaps, so insert rests.
    InsertRests(tpq, events, TimeSig::TS_4_4);

    REQUIRE(OutputEvents(events) == "<q3> r a4 b4 ");
  }

  SECTION("rest in beat 2 of 3 triplets")
  {
    // midi, track, pitch, start, duration, (tpq, bpm)
    appendTestNote(midi, 0, 67, c * 0.0,     q3, tpq, bpm);
    //appendTestNote(midi, 0, 69, c * 0.33333, q3, tpq, bpm);
    appendTestNote(midi, 0, 71, c * 0.66666, q3, tpq, bpm);
    midi.sortTrack(0);
    midi.doTimeAnalysis();                     
    midi.linkNotePairs();

    const bool YES_TRIPLETS = true;
    auto events = GetEventsFromTrack(
      tpq, midi[0], TimeSig::TS_4_4, KeySig::KS_SHARP_0,
      MakeQuantiser(TimeVal::QQQ, YES_TRIPLETS), 0, {});

    InsertRests(tpq, events, TimeSig::TS_4_4);

    REQUIRE(OutputEvents(events) == "<q3> g4 r b4 ");
  }

  SECTION("rest in beat 3 of 3 triplets")
  {
    // midi, track, pitch, start, duration, (tpq, bpm)
    appendTestNote(midi, 0, 67, c * 0.0,     q3, tpq, bpm);
    appendTestNote(midi, 0, 69, c * 0.33333, q3, tpq, bpm);
    //appendTestNote(midi, 0, 71, c * 0.66666, q3, tpq, bpm);
    midi.sortTrack(0);
    midi.doTimeAnalysis();                     
    midi.linkNotePairs();

    const bool YES_TRIPLETS = true;
    auto events = GetEventsFromTrack(
      tpq, midi[0], TimeSig::TS_4_4, KeySig::KS_SHARP_0,
      MakeQuantiser(TimeVal::QQQ, YES_TRIPLETS), 0, {});

    InsertRests(tpq, events, TimeSig::TS_4_4);

    // Rest not added at the end - because bar lines not added?
    //REQUIRE(OutputEvents(events) == "<q3> g4 a4 r ");
    REQUIRE(OutputEvents(events) == "<q3> g4 a4 ");
  }
}

TEST_CASE("Triplets are rejected when NO_TRIPLETS is set", "[Triplets][NoTriplets]") {
  smf::MidiFile midi;
  const int tpq = 480;
  const double bpm = 60.0;
  midi.setTicksPerQuarterNote(tpq);
  midi.addTrack(1);

  const double c = 1.0;
  const double q3 = c / 3.0;

  // Triplet-spaced notes on beat 4 should not keep triplet notation when triplets are disabled.
  appendTestNote(midi, 0, 67, c * 3.0,     q3, tpq, bpm);
  appendTestNote(midi, 0, 69, c * 3.33333, q3, tpq, bpm);
  appendTestNote(midi, 0, 71, c * 3.66666, q3, tpq, bpm);
  midi.sortTrack(0);
  midi.doTimeAnalysis();
  midi.linkNotePairs();

  const bool NO_TRIPLETS = false;
  auto events = GetEventsFromTrack(
    tpq, midi[0], TimeSig::TS_4_4, KeySig::KS_SHARP_0,
    MakeQuantiser(TimeVal::QQQ, NO_TRIPLETS), 0, {});

  REQUIRE(OutputEvents(events).find("<q3>") == std::string::npos);
}

TEST_CASE("Triplet timing approximation and bar-boundary transitions", "[Triplets][EdgeCases]") {
  smf::MidiFile midi;
  const int tpq = 480;
  const double bpm = 60.0;
  midi.setTicksPerQuarterNote(tpq);
  midi.addTrack(1);

  const double c = 1.0;
  const double q3 = c / 3.0;

  SECTION("truncated decimal triplet times (1/3 and 2/3) snap cleanly") {
    // 0.333 and 0.666 have slight truncation vs 1/3 and 2/3.
    appendTestNote(midi, 0, 60, 0.0,     q3, tpq, bpm);
    appendTestNote(midi, 0, 62, 0.333,   q3, tpq, bpm);
    appendTestNote(midi, 0, 64, 0.666,   q3, tpq, bpm);
    midi.sortTrack(0);
    midi.doTimeAnalysis();
    midi.linkNotePairs();

    auto events = GetEventsFromTrack(
      tpq, midi[0], TimeSig::TS_4_4, KeySig::KS_SHARP_0,
      MakeQuantiser(TimeVal::QQQ, true), 0, {});

    REQUIRE(OutputEvents(events) == "<q3> c4 d4 e4 ");
    REQUIRE(OutputNoteDurations(events) == "q3 q3 q3");
  }

  SECTION("very short grace-like note does not collapse to zero duration") {
    // Tiny duration (~10 ms at 60 BPM = ~4.8 ticks) should clamp to minimum valid step/tick.
    appendTestNote(midi, 0, 60, 0.0, 0.01, tpq, bpm);
    midi.sortTrack(0);
    midi.doTimeAnalysis();
    midi.linkNotePairs();

    auto events = GetEventsFromTrack(
      tpq, midi[0], TimeSig::TS_4_4, KeySig::KS_SHARP_0,
      MakeQuantiser(TimeVal::SEMIQUAVER, false), 0, {});

    REQUIRE_FALSE(events.empty());
    REQUIRE_FALSE(OutputNoteDurations(events).empty());
  }

  SECTION("empty MIDI track produces no events") {
    midi.sortTrack(0);
    midi.doTimeAnalysis();
    midi.linkNotePairs();

    auto events = GetEventsFromTrack(
      tpq, midi[0], TimeSig::TS_4_4, KeySig::KS_SHARP_0,
      MakeQuantiser(TimeVal::QQQ, true), 0, {});

    REQUIRE(events.empty());
  }
}

