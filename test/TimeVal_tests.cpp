#include "catch.hpp"
#include "Event.h"

using namespace MidiScore;

TEST_CASE("Double TimeVals", "[TimeVal]")
{
  REQUIRE(Double(TimeVal::QQQ) == TimeVal::SEMIQUAVER);
  REQUIRE(Double(TimeVal::SEMIQUAVER) == TimeVal::QUAVER);
  REQUIRE(Double(TimeVal::QUAVER) == TimeVal::CROTCHET);
  REQUIRE(Double(TimeVal::CROTCHET) == TimeVal::MINIM);
  REQUIRE(Double(TimeVal::MINIM) == TimeVal::SEMIBREVE);
  REQUIRE(Double(TimeVal::SEMIBREVE) == TimeVal::SB2);
  REQUIRE(Double(TimeVal::SB2) == TimeVal::SB4);
}
TEST_CASE("Double triplet TimeVals", "[TimeVal]")
{
  REQUIRE(Double(TimeVal::SEMI_TRIPLET) == TimeVal::QUAVER_TRIPLET);
  REQUIRE(Double(TimeVal::QUAVER_TRIPLET) == TimeVal::CROTCHET_TRIPLET);
}

TEST_CASE("Triplet TimeVals to string", "[TimeVal]")
{
  REQUIRE(TimeValString(TimeVal::SEMI_TRIPLET) == "qq3");
  REQUIRE(TimeValString(TimeVal::QUAVER_TRIPLET) == "q3");
  REQUIRE(TimeValString(TimeVal::CROTCHET_TRIPLET) == "c3");
}

TEST_CASE("Time val to string", "[TimeVal]")
{
  // Convert internal duration value to string recognised by
  //  MakeScore. (Some of these strings actually are NOT -- they 
  //  are for future MakeScore expansion.)

  // Dot defaults to 0
  REQUIRE(TimeValString(TimeVal::QQQ) == "qqq");
  REQUIRE(TimeValString(TimeVal::SEMIQUAVER) == "qq");
  REQUIRE(TimeValString(TimeVal::QUAVER) == "q");
  REQUIRE(TimeValString(TimeVal::CROTCHET) == "c");
  REQUIRE(TimeValString(TimeVal::MINIM) == "m");
  REQUIRE(TimeValString(TimeVal::SEMIBREVE) == "sb");
  REQUIRE(TimeValString(TimeVal::SB2) == "sb2");
  REQUIRE(TimeValString(TimeVal::SB4) == "sb4");

  REQUIRE(TimeValString(TimeVal::QQQ, 1) == "qqq.");
  REQUIRE(TimeValString(TimeVal::SEMIQUAVER, 1) == "qq.");
  REQUIRE(TimeValString(TimeVal::QUAVER, 1) == "q.");
  REQUIRE(TimeValString(TimeVal::CROTCHET, 1) == "c.");
  REQUIRE(TimeValString(TimeVal::MINIM, 1) == "m.");
  REQUIRE(TimeValString(TimeVal::SEMIBREVE, 1) == "sb.");
  REQUIRE(TimeValString(TimeVal::SB2, 1) == "sb2.");
  REQUIRE(TimeValString(TimeVal::SB4, 1) == "sb4.");

  // Multiple dots are supported, but not used
  REQUIRE(TimeValString(TimeVal::CROTCHET, 2) == "c..");
}

