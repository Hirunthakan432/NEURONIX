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
| [Turn Calibration v2](docs/experiments/turn-calibration-v2.md) | Right rotation, power 25, 2.0 s | Recorded |
| [Turn Calibration v3](docs/experiments/turn-calibration-v3.md) | Right rotation, power 15, 0.5 s | Program uploaded; valid run pending |

Programs:
- [V1 source](experiments/turn_calibration_v1.cpp)
- [V2 source](experiments/turn_calibration_v2.cpp)
- [V3 source](experiments/turn_calibration_v3.cpp)

The V2 run was observed to rotate almost in place. Sensor readings do not directly measure heading, so none of these experiments proves a 90-degree turn. The latest pasted output after sharing V3 still matched V2 (0.10-second intervals through 2.00 seconds); it has not been mislabeled as V3 data.

See the [RoboLabs integration notes](docs/robolabs-integration.md) before integrating experimental code.

## Team

**NEURONIX** — RoboGames 2027
