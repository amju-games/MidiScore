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

