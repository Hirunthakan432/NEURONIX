# NEURONIX — RoboGames 2027

Autonomous robotics software developed by team **NEURONIX** for RoboGames 2027.

## Project status

🚧 **In development** — algorithms will be validated in RoboLabs before being treated as competition-ready.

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
├── include/neuronix/     # Reusable C++ interfaces
├── src/                  # Algorithm implementations
├── tests/                # Standalone algorithm tests
├── CMakeLists.txt
└── README.md
```

## Build and run the algorithm tests

Requires a C++17 compiler and CMake.

```bash
cmake -S . -B build
cmake --build build
./build/neuronix_tests
```

## RoboLabs integration

The RoboLabs starter program and its robot API are platform-specific. We will integrate verified algorithms with the exact starter code rather than inventing replacement API calls. See [the integration notes](docs/robolabs-integration.md).

## Team

**NEURONIX** — RoboGames 2027
