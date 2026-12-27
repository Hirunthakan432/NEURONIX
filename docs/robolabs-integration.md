# RoboLabs integration notes

## Integration rule

Keep the RoboLabs-provided starter program as the source of truth for the simulator API. Do not guess function names, sensor orientation, motor behavior, or coordinate transforms.

## Known starter API

The starter code shared during planning exposed:

- `read_front()`, `read_left()`, `read_right()`: distance readings in millimetres; 2500 indicates no nearby object.
- `read_line(i)`: five line sensors, indexed 0 to 4 from left to right, with raw values from 0 to 1000.
- `set_motors(left, right)`: wheel commands in the range -100 to 100.
- `stop()`, `wait(seconds)`, `time()`, `beep()`.
- `report_line(slope, intercept)`: reports the estimated line.
- `choose_map(map, seed)`: selects the simulator map and seed.

Check these details against the current starter code before integration.

## Development sequence

1. Preserve an untouched copy of the original starter program.
2. Add one algorithm at a time.
3. Test sensor readings and coordinate assumptions in the simulator.
4. Verify turning and lap completion separately from line fitting.
5. Integrate box detection only after sensor offsets and thresholds are measured.
6. Record the map, seed, score, and output for each experiment.

## Line fitting

The reusable `neuronix::fit_line` function estimates `y = m*x + c` from measured points. It is independent of the RoboLabs API and can be tested locally with CMake.

Filtering, coordinate conversion, and sample selection belong in the RoboLabs integration layer.
