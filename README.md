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

## Latest RoboLabs experiment

**Turn Calibration v1** captured 20 sensor samples during a 2-second left-rotation command on `practice_easy`, seed 1. The test is open-loop and does not verify a 90-degree turn.

- [Calibration program](experiments/turn_calibration_v1.cpp)
- [Calibration results](docs/experiments/turn-calibration-v1.md)
- [RoboLabs integration notes](docs/robolabs-integration.md)

## Team

**NEURONIX** — RoboGames 2027
