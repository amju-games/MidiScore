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
}

