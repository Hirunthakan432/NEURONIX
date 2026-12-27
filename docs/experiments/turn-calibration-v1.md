# Turn Calibration v1 — Simulation Record

- Team: NEURONIX
- Event: RoboGames 2027, School Category, Phase 1
- Map: practice_easy (map 1)
- Seed: 1
- Rotation command: left, motors (-25, +25)
- Sampling interval: 0.10 seconds
- Samples: 20
- Commanded rotation duration: 2.0 seconds
- Status: sensor capture completed; turn angle not measured

## Purpose

Observe the five line sensors and three distance sensors during a short differential-motor rotation. This is an open-loop calibration experiment, not a verified 90-degree turn.

## Observed readings

| Time | Line sensors 0–4 | Front | Left | Right |
|---:|---|---:|---:|---:|
| 0.00 s | 60, 60, 928, 76, 60 | 1969 | 2184 | 184 |
| 0.10 s | 59, 71, 608, 728, 55 | 1978 | 2185 | 194 |
| 0.20 s | 70, 76, 40, 952, 532 | 2016 | 1898 | 210 |
| 0.30 s | 53, 76, 56, 112, 905 | 939 | 1226 | 229 |
| 0.40 s | 61, 79, 53, 64, 217 | 2191 | 906 | 253 |
| 0.50 s | 57, 68, 44, 67, 51 | 2341 | 719 | 283 |
| 0.60 s | 54, 65, 61, 73, 55 | 2500 | 597 | 320 |
| 0.70 s | 57, 65, 38, 55, 61 | 2500 | 512 | 369 |
| 0.80 s | 69, 69, 47, 55, 58 | 2500 | 449 | 435 |
| 0.90 s | 67, 79, 54, 52, 66 | 2460 | 401 | 528 |
| 1.00 s | 65, 63, 38, 66, 67 | 1065 | 365 | 670 |
| 1.10 s | 68, 67, 56, 58, 67 | 1122 | 336 | 912 |
| 1.20 s | 60, 81, 40, 72, 45 | 2119 | 313 | 1419 |
| 1.30 s | 67, 60, 44, 55, 61 | 2079 | 296 | 2083 |
| 1.40 s | 49, 74, 45, 64, 50 | 2070 | 282 | 2086 |
| 1.50 s | 46, 59, 60, 72, 52 | 2089 | 273 | 2117 |
| 1.60 s | 85, 81, 56, 73, 57 | 1087 | 268 | 1058 |
| 1.70 s | 839, 79, 48, 55, 56 | 710 | 266 | 2270 |
| 1.80 s | 912, 583, 44, 60, 52 | 518 | 269 | 1770 |
| 1.90 s | 455, 946, 180, 76, 44 | 402 | 277 | 2500 |
| 2.00 s | 47, 760, 894, 61, 65 | 327 | 291 | 2500 |

## Interpretation

- The line sensor readings changed substantially during the commanded movement.
- Distance sensor readings also changed, consistent with the robot changing its orientation relative to nearby arena boundaries and objects.
- The log does not establish the final heading or prove that the robot rotated exactly 90 degrees.
- There is no encoder, gyro, compass, or direct heading function in the supplied API excerpt.
- The calibration run ended without calling `report_line()`. Its 0/100 score is therefore not a navigation-performance result.

## Next experiment

Repeat a controlled sensor-capture test for the opposite rotation direction, using the same map, seed, motor magnitude, sample interval, and sample count. Compare the readings and inspect the simulator animation. Do not infer a turn angle from elapsed time alone.

## API reference confirmed from the supplied `robot_api.h`

- `read_front()`, `read_left()`, `read_right()`
- `read_line(0..4)`
- `set_motors(left, right)`
- `stop()`, `wait(seconds)`, `time()`, `beep()`
- `report_line(m, c)`
- `choose_map(map, seed)`

The RoboLabs program includes `robot.h`; the supplied `robot_api.h` excerpt documents the API macro declarations and is not the include used by the starter program.
