# NEURONIX — RoboGames 2027

Autonomous robotics software developed by team **NEURONIX** for RoboGames 2027.

## Project status

🚧 **In development** — algorithms are being tested individually in RoboLabs before being treated as competition-ready.

## Goals

- Read and interpret robot sensors.
- Follow the arena line and navigate safely.
- Detect and estimate box locations.
- Estimate the arena reference line from measured points.
- Test algorithms independently before integrating them with the RoboLabs starter program.

## Repository layout

```text
.
├── docs/                 # Design notes and RoboLabs integration guide
├── experiments/          # Simulator calibration programs and records
├── include/neuronix/     # Reusable C++ interfaces
├── src/                  # Algorithm implementations
├── tests/                # Standalone algorithm tests
├── CMakeLists.txt
└── README.md
```

## Build and run the standalone algorithm tests

Requires a C++17 compiler and CMake.

```bash
cmake -S . -B build
cmake --build build
./build/neuronix_tests
```

These commands test the standalone line-fitting component; they do not run the RoboLabs simulator program.

## RoboLabs calibration experiments

| Experiment | Configuration | Status |
|---|---|---|
| [Turn Calibration v1](docs/experiments/turn-calibration-v1.md) | Left rotation, power 25, 2.0 s | Recorded |
| [Turn Calibration v2](docs/experiments/turn-calibration-v2.md) | Right rotation, power 25, 2.0 s | Recorded; operator observed near-in-place rotation |
| [Turn Calibration v3](docs/experiments/turn-calibration-v3.md) | Right rotation, power 15, 0.5 s | Run confirmed; readings recorded |
| [Turn Calibration v4](docs/experiments/turn-calibration-v4.md) | Right differential command, power 15, 0.5 s; strongest line sensor recorded | Run confirmed; readings recorded |
| [Turn Calibration v5](docs/experiments/turn-calibration-v5.md) | Sensor-based stop: sensor 0 above 800 for 2 consecutive samples | Detection confirmed at 0.45 s in one run |
| [Turn Calibration v6](docs/experiments/turn-calibration-v6.md) | Reverse motor command; sensor 4 above 800 for 2 consecutive samples | Detection confirmed at 0.45 s in one run |
| [Turn Calibration v7](docs/experiments/turn-calibration-v7.md) | Full five-sensor capture during reverse motor command | Captured 10 samples over 0.50 s; strongest sensor sequence 2 → 3 → 4 |
| [Turn Calibration v8](docs/experiments/turn-calibration-v8.md) | Weighted average of five sensor indices during reverse motor command | Weighted position increased from 2.072 to 3.483 in one run |\n| [Turn Calibration v9](docs/experiments/turn-calibration-v9.md) | Three-sample moving average compared with raw weighted sensor position | Smoothed position increased from 2.072 to 3.406; 0.077 below raw at final sample |\n| [Turn Calibration v10](docs/experiments/turn-calibration-v10.md) | Raw, three-sample average, and adaptive exponential smoothing comparison | Final raw 3.483, moving average 3.406, adaptive 3.377 |\n| [Turn Calibration v11](docs/experiments/turn-calibration-v11.md) | Sensor-frame validation and signal-quality diagnostics | Added; simulator run pending |

Programs:
- [V1 source](experiments/turn_calibration_v1.cpp)
- [V2 source](experiments/turn_calibration_v2.cpp)
- [V3 source](experiments/turn_calibration_v3.cpp)
- [V4 source](experiments/turn_calibration_v4.cpp)
- [V5 source](experiments/turn_calibration_v5.cpp)
- [V6 source](experiments/turn_calibration_v6.cpp)
- [V7 source](experiments/turn_calibration_v7.cpp)
- [V8 source](experiments/turn_calibration_v8.cpp)\n- [V9 source](experiments/turn_calibration_v9.cpp)\n- [V10 source](experiments/turn_calibration_v10.cpp)\n- [V11 source](experiments/turn_calibration_v11.cpp)

V11 adds sensor-range validation, rejects zero-total frames, and records the five readings, strongest sensor, signal sum, raw weighted position, three-sample average, adaptive estimate, and a provisional signal-quality index. Its simulator run is pending; the quality index is an uncalibrated diagnostic heuristic, not a probability or validated confidence score. V10 compared raw weighted position, a three-sample moving average, and adaptive exponential smoothing. At the final sample these were 3.483, 3.406, and 3.377 respectively; the adaptive coefficient switched between 0.25 and 0.75 based on the configured change threshold. This single calibration run does not validate navigation performance. V9 compared the raw weighted sensor index with a three-sample moving average: raw position increased from 2.072 to 3.483, while the smoothed value increased from 2.072 to 3.406. The smoothing reduced short-term changes but introduced lag; these values are sensor-array indices, not world coordinates or heading. V3 and V4 produced substantial changes in the five line-sensor readings and distance-sensor readings. V4 recorded the strongest sensor changing from index 2 to 1 to 0. V5 successfully stopped after two consecutive qualifying readings from sensor 0. V6, using the opposite motor command, stopped after two consecutive qualifying readings from sensor 4. V7 captured all five sensors and recorded the strongest-sensor sequence 2 → 3 → 4. V8 calculated a weighted sensor index that increased from 2.072 to 3.483 as the response shifted toward sensor 4. These experiments did not measure heading or verify a 90-degree turn. They are calibration data, not validated navigation controllers.

See the [RoboLabs integration notes](docs/robolabs-integration.md) before integrating experimental code.

## Team

**NEURONIX** — RoboGames 2027
