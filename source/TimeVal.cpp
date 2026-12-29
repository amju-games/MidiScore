#include <array>
#include <iostream>
#include <map>
#include "TimeVal.h"

namespace MidiScore
{
int CalcTpqMultipleForTimeVal(int tpq, TimeVal t)
{
  // Calc multiple of tpq according to TimeVal, using int arith only.

  // Yes, this sucks but we detect missing values
  switch (t)
  {
  case TimeVal::NONE:
    std::cout << "Bad TimeVal (NONE) in CalcTpqMultipleForTimeVal.\n";
    return 0;
  case TimeVal::QQQ:
    return tpq / 8;
  case TimeVal::SEMI_TRIPLET:
    return tpq / 6;
  case TimeVal::SEMIQUAVER:
    return tpq / 4;
  case TimeVal::QUAVER_TRIPLET:
    return tpq / 3;
  case TimeVal::QUAVER:
    return tpq / 2;
  case TimeVal::CROTCHET_TRIPLET:
    return tpq * 2 / 3;
  case TimeVal::CROTCHET:
    return tpq;
  case TimeVal::MINIM:
    return tpq * 2;
  case TimeVal::SEMIBREVE:
    return tpq * 4;
  case TimeVal::SB2:
    return tpq * 8;
  case TimeVal::SB4:
    return tpq * 16;
  default:
    std::cout << "Unrecognised TimeVal in CalcTpqMultipleForTimeVal.\n";
    return 0;
  }
}

TimeVal GetTimeValFromString(const std::string& s)
{
  static const std::map<std::string, TimeVal> TVS =
  {
    { "qqq", TimeVal::QQQ },
    { "qq", TimeVal::SEMIQUAVER },
    { "q", TimeVal::QUAVER },
    { "c", TimeVal::CROTCHET },
    { "m", TimeVal::MINIM },
    { "sb", TimeVal::SEMIBREVE },
    { "sb2", TimeVal::SB2 },
    { "sb4", TimeVal::SB4 },
  };

  if (TVS.find(s) != TVS.end())
    return TVS.at(s);

  std::cout << "Unrecognised TimeVal string " << s 
    << " in GetTimeValFromString!\n";

  return TimeVal::NONE;
}

std::string TimeValString(TimeVal tv, int dots)
{
  std::string res;
  // Yes, this sucks but we detect missing values
  switch (tv)
  {
  case TimeVal::NONE:
    std::cout << "Bad TimeVal (NONE) in TimeValString.\n";
    res = "*BAD*";
    break;
  case TimeVal::QQQ:
    res = "qqq";
    break;
  case TimeVal::SEMI_TRIPLET:
    res = "qq3";
    break;
  case TimeVal::SEMIQUAVER:
    res = "qq";
    break;
  case TimeVal::QUAVER_TRIPLET:
    res = "q3";
    break;
  case TimeVal::QUAVER:
    res = "q";
    break;
  case TimeVal::CROTCHET_TRIPLET:
    res = "c3";
    break;
  case TimeVal::CROTCHET:
    res = "c";
    break;
  case TimeVal::MINIM:
    res = "m";
    break;
  case TimeVal::SEMIBREVE:
    res = "sb";
    break;
  case TimeVal::SB2:
    res = "sb2";
    break;
  case TimeVal::SB4:
    res = "sb4";
    break;
  default:
    std::cout << "Unrecognised TimeVal in TimeValString.\n";
    res = "*UNRECOGNISED*";
    break;
  }

  // Add dots to string
  res += std::string(dots, '.');
  return res;
}

TimeVal Double(TimeVal tv)
{
  // Yes, this sucks but we detect missing values
  switch (tv)
  {
  case TimeVal::NONE:
    std::cout << "Bad TimeVal (NONE) in Double.\n";
    return TimeVal::NONE;
  case TimeVal::QQQ:
    return TimeVal::SEMIQUAVER;
  case TimeVal::SEMI_TRIPLET:
    return TimeVal::QUAVER_TRIPLET;
  case TimeVal::SEMIQUAVER:
    return TimeVal::QUAVER;
  case TimeVal::QUAVER_TRIPLET:
    return TimeVal::CROTCHET_TRIPLET;
  case TimeVal::QUAVER:
    return TimeVal::CROTCHET;
  case TimeVal::CROTCHET_TRIPLET:
    std::cout << "Unsupported TimeVal (CROTCHET_TRIPLET) in Double.\n";
    return TimeVal::NONE;
  case TimeVal::CROTCHET:
    return TimeVal::MINIM;
  case TimeVal::MINIM:
    return TimeVal::SEMIBREVE;
  case TimeVal::SEMIBREVE:
    return TimeVal::SB2;
  case TimeVal::SB2:
    return TimeVal::SB4;
  case TimeVal::SB4:
    std::cout << "Unsupported TimeVal (SB4) in Double.\n";
    return TimeVal::NONE;
  default:
    std::cout << "Unrecognised TimeVal in Double.\n";
    return TimeVal::NONE;
  }
}

const std::vector<std::tuple<int, TimeVal, int>>
  CalcTpqsTriplets(int tpq)
{
  // Set up sequence of exact multiples of tpq.
  // Each element here is tpq multiple, time val, and number of dots.
  // (Could insert more elements to support double dots.)
  // Not static, tpq can be different each time!
  return
  {
    { tpq / 8,      TimeVal::QQQ,              0 }, // qqq
    { tpq / 6,      TimeVal::SEMI_TRIPLET,     0 }, // qq3
    { tpq / 4,      TimeVal::SEMIQUAVER,       0 }, // qq
    { tpq / 3,      TimeVal::QUAVER_TRIPLET,   0 }, // q3
    { tpq / 2,      TimeVal::QUAVER,           0 }, // q
    { tpq * 2 / 3,  TimeVal::CROTCHET_TRIPLET, 0 }, // c3
    { tpq,          TimeVal::CROTCHET,         0 }, // c
    { 2 * tpq,      TimeVal::MINIM,            0 }, // m
    { 4 * tpq,      TimeVal::SEMIBREVE,        0 }, // sb
    { 8 * tpq,      TimeVal::SB2,              0 }, // sb2
    { 16 * tpq,     TimeVal::SB4,              0 }, // sb4
  };
}

const std::vector<std::tuple<int, TimeVal, int>>
  CalcTpqs(int tpq)
{
  // NO TRIPLETS
  return
  {
    { tpq / 8,      TimeVal::QQQ,         0 }, // qqq
    { tpq / 4,      TimeVal::SEMIQUAVER,  0 }, // qq
    { tpq / 2,      TimeVal::QUAVER,      0 }, // q
    { tpq,          TimeVal::CROTCHET,    0 }, // c
    { 2 * tpq,      TimeVal::MINIM,       0 }, // m
    { 4 * tpq,      TimeVal::SEMIBREVE,   0 }, // sb
    { 8 * tpq,      TimeVal::SB2,         0 }, // sb2
    { 16 * tpq,     TimeVal::SB4,         0 }, // sb4
  };
}

const std::vector<std::tuple<int, TimeVal, int>>
  CalcTpqsDots(int tpq)
{
  // NO TRIPLETS
  return
  {
    { tpq / 8,      TimeVal::QQQ,         0 }, // qqq
    { 3 * tpq / 16, TimeVal::QQQ,         1 }, // qqq.
    { tpq / 4,      TimeVal::SEMIQUAVER,  0 }, // qq
    { 3 * tpq / 8,  TimeVal::SEMIQUAVER,  1 }, // qq.
    { tpq / 2,      TimeVal::QUAVER,      0 }, // q
    { 3 * tpq / 4,  TimeVal::QUAVER,      1 }, // q.
    { tpq,          TimeVal::CROTCHET,    0 }, // c
    { 3 * tpq / 2,  TimeVal::CROTCHET,    1 }, // c.
    { 2 * tpq,      TimeVal::MINIM,       0 }, // m
    { 3 * tpq,      TimeVal::MINIM,       1 }, // m.
    { 4 * tpq,      TimeVal::SEMIBREVE,   0 }, // sb
    { 6 * tpq,      TimeVal::SEMIBREVE,   1 }, // sb.
    { 8 * tpq,      TimeVal::SB2,         0 }, // sb2
    { 12 * tpq,     TimeVal::SB2,         1 }, // sb2.
    { 16 * tpq,     TimeVal::SB4,         0 }, // sb4
    { 24 * tpq,     TimeVal::SB4,         1 }, // sb4.
  };
}

const std::vector<std::tuple<int, TimeVal, int>>
  CalcTpqsDotsTriplets(int tpq)
{
  return
  {
    { tpq / 8,      TimeVal::QQQ,         0 }, // qqq
    { tpq / 6,      TimeVal::SEMI_TRIPLET,     0 }, // qq3
    { 3 * tpq / 16, TimeVal::QQQ,         1 }, // qqq.
    { tpq / 4,      TimeVal::SEMIQUAVER,  0 }, // qq
    { tpq / 3,      TimeVal::QUAVER_TRIPLET,   0 }, // q3
    { 3 * tpq / 8,  TimeVal::SEMIQUAVER,  1 }, // qq.
    { tpq / 2,      TimeVal::QUAVER,      0 }, // q
    { tpq * 2 / 3,  TimeVal::CROTCHET_TRIPLET, 0 }, // c3
    { 3 * tpq / 4,  TimeVal::QUAVER,      1 }, // q.
    { tpq,          TimeVal::CROTCHET,    0 }, // c
    { 3 * tpq / 2,  TimeVal::CROTCHET,    1 }, // c.
    { 2 * tpq,      TimeVal::MINIM,       0 }, // m
    { 3 * tpq,      TimeVal::MINIM,       1 }, // m.
    { 4 * tpq,      TimeVal::SEMIBREVE,   0 }, // sb
    { 6 * tpq,      TimeVal::SEMIBREVE,   1 }, // sb.
    { 8 * tpq,      TimeVal::SB2,         0 }, // sb2
    { 12 * tpq,     TimeVal::SB2,         1 }, // sb2.
    { 16 * tpq,     TimeVal::SB4,         0 }, // sb4
    { 24 * tpq,     TimeVal::SB4,         1 }, // sb4.
  };
}

const std::vector<std::tuple<int, TimeVal, int>>
  CalcTpqMultiples(int tpq, bool withDots, bool withTriplets)
{
  if (withDots & withTriplets) return CalcTpqsDotsTriplets(tpq);
  if (!withDots & withTriplets) return CalcTpqsTriplets(tpq);
  if (withDots & !withTriplets) return CalcTpqsDots(tpq);
  return CalcTpqs(tpq);
} 
}

