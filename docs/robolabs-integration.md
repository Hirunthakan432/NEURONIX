# RoboLabs integration notes

## Integration rule

Keep the RoboLabs-provided starter program as the source of truth for the simulator API. Do not guess function names, sensor orientation, motor behavior, or coordinate transforms.

The shared starter program includes `robot.h`. The supplied `robot_api.h` is an API declaration excerpt; it is not the header to include directly in the RoboLabs program.

## Confirmed API

- `read_front()`, `read_left()`, `read_right()`: distance readings in millimetres; 2500 indicates no nearby object.
- `read_line(i)`: five line sensors, indexed 0 to 4 from left to right, with raw values from 0 to 1000.
- `set_motors(left, right)`: wheel commands in the range -100 to 100.
- `stop()`, `wait(seconds)`, `time()`, `beep()`.
- `report_line(slope, intercept)`: reports the estimated line and ends the run.
- `choose_map(map, seed)`: selects the simulator map and seed; call first in `main_program`.

The supplied API excerpt does not expose wheel encoders, a gyro, compass, heading, or direct robot coordinates.

## Development status

### Implemented as standalone code

- Ordinary least-squares line fitting in `src/line_fit.cpp`.
- Basic CMake test scaffold.
- Turn sensor-capture experiment in `experiments/turn_calibration_v1.cpp`.

### Not yet validated as competition behavior

- 90-degree corner turning.
- Full-lap navigation.
- Coordinate estimation around all four sides.
- Accurate box-centre estimation.
- Line-following controller tuning.
- End-to-end line report from measured box coordinates.

## Turn Calibration v1

The first calibration run used map 1, seed 1, motor commands (-25, +25), 0.10-second sampling, and 20 samples. It captured all five line sensors and three distance sensors. The run did not measure heading, so it does not establish a 90-degree turn.

See [the full experiment record](experiments/turn-calibration-v1.md).

## Development sequence

1. Preserve an untouched copy of the original starter program.
2. Add one algorithm at a time.
3. Test sensor readings and coordinate assumptions in the simulator.
4. Compare both turn directions under controlled conditions.
5. Verify corner turning and lap completion separately from line fitting.
6. Integrate box detection only after sensor offsets and thresholds are measured.
7. Record the map, seed, score, and output for each experiment.

## Line fitting

The reusable `neuronix::fit_line` function estimates `y = m*x + c` from measured points. It is independent of the RoboLabs API and can be tested locally with CMake.

Filtering, coordinate conversion, and sample selection belong in the RoboLabs integration layer.
