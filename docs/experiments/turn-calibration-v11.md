# Turn Calibration V11 — Sensor Quality Diagnostics

## Objective

Extend V10's raw, moving-average, and adaptive sensor-position comparison with frame validation and additional diagnostics.

V11 records:
- All five line-sensor readings.
- The strongest sensor and its value.
- The sum of the five readings.
- Raw weighted sensor position.
- Three-sample moving average.
- Adaptive exponential estimate.
- Valid and invalid frame counts.
- A provisional signal-quality index for comparison during calibration.

## Configuration

- Map: 1 (`practice_easy`)
- Seed: 1
- Motor command: `(-15, +15)`
- Sampling interval: 0.05 seconds
- Test duration: 0.50 seconds
- Moving-average window: 3 valid samples
- Adaptive change threshold: 0.30 sensor-index units
- Alpha for smaller changes: 0.25
- Alpha for larger changes: 0.75
- Accepted sensor range: 0–1000

## Frame validation

A frame is rejected if any sensor reading is outside the documented 0–1000 range, or if the sum of all five readings is zero. Rejected frames are counted and do not enter the filters.

## Calculations

The raw weighted sensor index is:

`position = (0s0 + 1s1 + 2s2 + 3s3 + 4s4) / (s0+s1+s2+s3+s4)`

The moving average uses the most recent three valid positions (or fewer during startup).

Adaptive smoothing uses:

`adaptive_new = alpha * raw + (1 - alpha) * adaptive_previous`

Alpha is 0.75 when the absolute difference from the previous adaptive estimate is at least 0.30; otherwise it is 0.25.

The provisional quality index is:

`100 * (total / 5000) * (peak / 1000)`

This is an uncalibrated diagnostic heuristic, not a probability, statistical confidence, or proof that the robot is correctly positioned. Record it alongside the raw sensor values and calibrate it against known simulator situations before using it in control decisions.

## Run and interpretation

Run `experiments/turn_calibration_v11.cpp` in the RoboLabs environment using the same starter program and simulator setup as V10. Compare repeated runs with the same map and seed.

V11 is a short sensor-calibration experiment. It does not attempt a corner turn, complete a lap, estimate heading, or report the competition reference line. No performance result is claimed until an actual simulator output is recorded.

## Source

See [V11 source](../../experiments/turn_calibration_v11.cpp).
