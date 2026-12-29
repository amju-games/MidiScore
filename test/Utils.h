#pragma once

#include "Event.h"

namespace MidiScore
{
// Util functions for tests

// Create one note event 
Event n(int pitch, int start, int duration, int tpq);

// Create a rest event
Event r(int start, int duration, int tpq);

// Create a barline event
Event barline(int start, int tpq);

Event tie(int start);

// Convert time in seconds to ticks
int secondsToTicks(double sec, int tpq, double bpm);

// Append a note to a MIDI track
void appendTestNote(
  smf::MidiFile& midi,
  int track,
  int pitch,
  double startTimeSec,
  double durationSec,
  int ticksPerQuarter = 480,
  double bpm = 120.0);
}

