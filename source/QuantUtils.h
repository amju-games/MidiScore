#pragma once

#include <cstdint>
#include <vector>
#include "TimeVal.h"

namespace MidiScore
{
// Quantise the given Event start time and optionally duration.
// e: event to quantise
// tpq: ticks per quarter note
// subdivision: grid size
// allowTriplets: if true, we can align note timings on triplet boundaries
// quantiseDuration: if true, we quantise duration as well as start time.
// Returns true if successful, else false.
bool QuantiseOneEvent(Event& e, int tpq, TimeVal subdivision, 
  bool allowTriplets, bool quantiseDuration);

// Convert TimeVal to subdivisions value used in buid_grid_steps:
// crotchet -> 4
// quaver -> 8
// semiquaver -> 16
// etc.
int TimeValToSubdivision(TimeVal tv);

/**
 * @brief Builds sorted candidate grid step sizes (in ticks) for quantisation.
 *
 * @param tpq Ticks per quarter note (resolution of the MIDI timing grid); must be positive.
 * @param subdivision Note subdivision denominator (for example, 8 for eighth notes, 16 for sixteenth notes); must be positive.
 * @param allow_triplets When true, includes triplet step sizes alongside straight steps; when false, only straight steps are included.
 * @return Sorted, deduplicated list of grid step sizes in ticks. 
 *  NB Size of this vec is expected to be 1 or 2.
 * @throws std::invalid_argument If tpq or subdivision is less than or equal to 0.
 */  
std::vector<double> build_grid_steps(
  int tpq, int subdivision, bool allow_triplets);

/**
 * @brief Snaps a tick value to the nearest integer multiple of a single grid step.
 *
 * @param value Raw tick position or duration to snap.
 * @param step Grid step size in ticks.
 * @param min_multiple Minimum allowed step multiple (use 0 for start times, 1 or higher for non-zero durations).
 * @return Quantised tick value as a 64-bit signed integer.
 */
std::int64_t snap_to_step(
  double value, double step, std::int64_t min_multiple = 0);

/**
 * @brief Finds the closest snapped tick value across all candidate grid steps.
 *
 * @param raw_value Original tick position or duration before quantisation.
 * @param steps Candidate grid step sizes in ticks (typically from build_grid_steps).
 * @param min_multiple Minimum allowed step multiple passed to snap_to_step for each candidate grid.
 * @return The snapped tick value with the smallest absolute error relative to raw_value.
 */
std::int64_t best_snap_for_value(
  std::int64_t raw_value,
  const std::vector<double>& steps,
  std::int64_t min_multiple);

}

