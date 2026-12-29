#pragma once

#include <string>
#include <tuple>
#include <vector>

namespace MidiScore
{
enum class TimeVal
{
  NONE,

  QQQ,              // tpq/8
  SEMI_TRIPLET,     // tpq/6: three 'semiquavers' in time of one quaver
  SEMIQUAVER,       // tpq/4
  QUAVER_TRIPLET,   // tpq/3: three 'quavers' in time of one crotchet
  QUAVER,           // tpq/2
  CROTCHET_TRIPLET, // tpq*2/3: three 'crotchets' in time of one minim
  CROTCHET,         // tpq
  MINIM,
  SEMIBREVE,
  SB2,
  SB4
};

// Return the TimeVal with double the duration of tv.
TimeVal Double(TimeVal tv);

// * TimeValString *
// Return string for timeval, in juliet notation format, suitable for
//  makescore.
std::string TimeValString(TimeVal t, int dots = 0);

// Return TimeVal from string, for converting command-line params to
//  TimeVals.
TimeVal GetTimeValFromString(const std::string& s);

// * CalcTpqMultipleForTimeVal *
// Calc tpq multiplied by the TimeVal. A crotchet time val means
//  a multiplier of 1; minim multiplies by 2, 
//  quaver multiplies by 0.5, etc.
// All the arithmetic uses ints, and event start times and durations 
//  are ints, so there are no float precision issues to worry about.
//
// E.g.: CalcTpqMultipleForTimeVal(16, <minim>) => 32
// E.g.: CalcTpqMultipleForTimeVal(100, <quaver>) => 50
int CalcTpqMultipleForTimeVal(int tpq, TimeVal t);

// * CalcTpqMultiples *
// Return vec of all multiples of the given tpq.
// Each tuple returned is: <ticks, TimeVal, num dots>. 
// If withDots is true, the vec includes dotted time values.
// If withTriplets is true, the vec includes triplet time values.
const std::vector<std::tuple<int, TimeVal, int>>
  CalcTpqMultiples(int tpq, bool withDots = true, 
  bool withTriplets = true);
}

