#pragma once

#include "Event.h"

namespace MidiScore
{
// * Quantiser *
// Interface for different quantisation strategies.
class Quantiser
{
public:
  Quantiser(TimeVal res = TimeVal::NONE, bool allowTriplets = false) : 
    m_res(res), m_allowTriplets(allowTriplets) {}

  virtual ~Quantiser() = default;

  // Quantise start time and duration of one event
  virtual void QuantiseStartDuration(int tpq, Event& e) const = 0;

  // Second pass over all events
  virtual void SecondPass(Events& events) const = 0;

  bool AllowTriplets() const { return m_allowTriplets; }
  
protected:
  TimeVal m_res; // grid resolution
  bool m_allowTriplets = false; // check for triplets
};

// * MakeQuantiser *
// Create instance of Quantiser sub type according to params 
//  (TODO add more params as required).
// Return ref to the instance, (which will persist on the heap until 
//  process end).
Quantiser& MakeQuantiser(TimeVal res, bool allowTriplets);

// * MonoQuantiser *
// Quantises for a monophonic instrument; i.e. no overlapping notes.
class MonoQuantiser : public Quantiser
{
public:
  MonoQuantiser(TimeVal res, bool allowTriplets) : Quantiser(res, allowTriplets) {} 

  void QuantiseStartDuration(int tpq, Event& e) const override;
  void SecondPass(Events& events) const override;
};

// * NullQuantiser *
// For when we don't need to quantise at all.
class NullQuantiser : public Quantiser
{
public:
  NullQuantiser() = default;

  void QuantiseStartDuration([[maybe_unused]]int tpq, [[maybe_unused]] Event& e) const override {}
  void SecondPass([[maybe_unused]] Events& events) const override {}
};
}

