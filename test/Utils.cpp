#include "Utils.h"

namespace MidiScore
{
// Create one note event
Event n(int pitch, int start, int duration, int tpq)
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

// Create a rest event
Event r(int start, int duration, int tpq)
{
  Event e;
  e.m_type = EventType::REST;
  e.m_start = start;
  e.m_duration = duration;
  e.m_end = start + duration;
  e.SetTimeVal(tpq);
  return e;
}

// Create a barline event
Event barline(int start, int tpq) 
{
  Event e;
  e.m_type = EventType::BARLINE;
  e.m_start = start;
  e.m_duration = 0; 
  e.m_end = start + e.m_duration;
  e.SetTimeVal(tpq);
  return e;
}

Event tie(int start)
{
  Event e;
  e.m_type = EventType::TIE;
  e.m_start = start;
  e.m_duration = 0; 
  e.m_end = start + e.m_duration;
  return e;
}

int secondsToTicks(double sec, int tpq, double bpm)
{
  double beatsPerSecond = bpm / 60.0;
  double beats = sec * beatsPerSecond;
  int ticks = static_cast<int>(std::round(beats * tpq));
  return ticks;
}

// Helper function to append a note to a MIDI track
void appendTestNote(
  smf::MidiFile& midi, 
  int track, 
  int pitch, 
  double startTimeSec, 
  double durationSec, 
  int ticksPerQuarter,
  double bpm) 
{
  smf::MidiEvent on, off;
  on.makeNoteOn(0, pitch, 100);
  on.seconds = startTimeSec;
  on.tick = secondsToTicks(startTimeSec, ticksPerQuarter, bpm);

  //static_cast<int>(startTimeSec * 2.0 * ticksPerQuarter); 
  // assumes 120 BPM (2 ticks/ms @ 480 TPQ)

  off.makeNoteOff(0, pitch);
  off.seconds = startTimeSec + durationSec;
  off.tick = secondsToTicks(startTimeSec + durationSec, ticksPerQuarter, bpm);

  //static_cast<int>((startTimeSec + durationSec) * 2.0 * ticksPerQuarter);

  midi[track].append(on);
  midi[track].append(off);
}
}

