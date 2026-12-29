#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>
#include "Event.h"
#include "QuantUtils.h"

namespace MidiScore
{
std::vector<double> build_grid_steps(int tpq, int subdivision, bool allow_triplets) {
    if (tpq <= 0 || subdivision <= 0) {
        throw std::invalid_argument("tpq and subdivision must be positive integers.");
    }

    // Quarter note = tpq ticks; e.g., subdivision = 16 -> tpq / 4 ticks per 16th note.
    const double straight_step = (static_cast<double>(tpq) * 4.0) / static_cast<double>(subdivision);
    std::vector<double> steps{straight_step};

    if (allow_triplets) {
        // Three triplet notes fit in the span of two straight notes of the same subdivision.
        const double triplet_step = straight_step * (2.0 / 3.0);
        steps.push_back(triplet_step);
    }

    std::sort(steps.begin(), steps.end());
    steps.erase(std::unique(steps.begin(), steps.end()), steps.end());
    return steps;
}

std::int64_t snap_to_step(double value, double step, std::int64_t min_multiple) {
    std::int64_t multiple = static_cast<std::int64_t>(std::llround(value / step));
    if (multiple < min_multiple) {
        multiple = min_multiple;
    }
    return static_cast<std::int64_t>(std::llround(static_cast<double>(multiple) * step));
}

std::int64_t best_snap_for_value(
    std::int64_t raw_value,
    const std::vector<double>& steps,
    std::int64_t min_multiple
) {
    std::int64_t best_candidate = snap_to_step(static_cast<double>(raw_value), steps.front(), min_multiple);
    std::int64_t best_error = std::llabs(best_candidate - raw_value);

    for (std::size_t i = 1; i < steps.size(); ++i) {
        const std::int64_t candidate = snap_to_step(static_cast<double>(raw_value), steps[i], min_multiple);
        const std::int64_t error = std::llabs(candidate - raw_value);
        if (error < best_error) {
            best_error = error;
            best_candidate = candidate;
        }
    }

    return best_candidate;
}

int TimeValToSubdivision(TimeVal tv)
{
  switch (tv)
  {
  case TimeVal::SEMIBREVE:
    return 1;

  case TimeVal::MINIM:
    return 2;

  case TimeVal::CROTCHET:
    return 4;

  case TimeVal::QUAVER:
    return 8;

  case TimeVal::SEMIQUAVER:
    return 16;

  case TimeVal::QQQ:
    return 32;

  default:
    /*
    std::cout << "Unsupported TimeVal in TimeValToSubdivision: "
      << TimeValString(tv) 
      << "\n";
    */
    return 0;
  }
}

bool QuantiseOneEvent(
  Event& note, int tpq, TimeVal tv,
  bool allowTriplets, bool quantiseDuration)
{
  const auto subdivision = TimeValToSubdivision(tv);
  if (subdivision == 0) return false;

  const auto steps = build_grid_steps(tpq, subdivision, allowTriplets);
  const auto best_start = best_snap_for_value(note.m_unquantisedStart, steps, 0);
  std::int64_t best_duration = 1;
  if (quantiseDuration) 
    best_duration = best_snap_for_value(note.m_unquantisedDuration, steps, 1);
  else
    best_duration = std::max<std::int64_t>(1, note.m_unquantisedDuration);

  note.m_start = best_start;
  note.m_duration = best_duration;
  return true;
}
}

