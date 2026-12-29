# RoboLabs integration notes

## Integration rule

Keep the RoboLabs-provided starter program as the source of truth for the simulator API. Do not guess function names, sensor orientation, motor behavior, or coordinate transforms.

The shared starter program includes robot.h. The supplied robot_api.h is an API declaration excerpt; it is not the header to include directly in the RoboLabs program.

## Confirmed API

- read_front(), read_left(), read_right(): distance readings in millimetres; 2500 indicates no nearby object.
- read_line(i): five line sensors, indexed 0 to 4 from left to right, with raw values from 0 to 1000.
- set_motors(left, right): wheel commands in the range -100 to 100.
- stop(), wait(seconds), time(), beep().
- report_line(slope, intercept): reports the estimated line and ends the run.
- choose_map(map, seed): selects the simulator map and seed; call first in main_program.

The supplied API excerpt does not expose wheel encoders, a gyro, compass, heading, or direct robot coordinates.

## Development status

### Implemented as standalone code

- Ordinary least-squares line fitting in src/line_fit.cpp.
- Basic CMake test scaffold.
- Turn sensor-capture and detection experiments v1 through v8.

### Not yet validated as competition behavior

- 90-degree corner turning.
- Full-lap navigation.
- Coordinate estimation around all four sides.
- Accurate box-centre estimation.
- Line-following controller tuning.
- End-to-end line report from measured box coordinates.

## Turn calibration experiments

### V1 — Left rotation

Map 1, seed 1, motor command (-25, +25), 0.10-second sampling, 20 samples (2 seconds). The experiment captured five line sensors and three distance sensors. It did not measure heading.

See [V1 results](experiments/turn-calibration-v1.md).

### V2 — Right rotation

Map 1, seed 1, motor command (+25, -25), 0.10-second sampling, 20 samples (2 seconds). The operator observed that the robot rotated almost in place. The sensor readings changed substantially, but they do not establish a rotation angle or a 90-degree turn.

See [V2 source](../experiments/turn_calibration_v2.cpp) and [V2 results](experiments/turn-calibration-v2.md).

### V3 — Controlled right turn

Map 1, seed 1, motor command (+15, -15), 0.05-second sampling, 10 samples (0.50 seconds). The run was confirmed by the V3 header, 0.05-second timestamps, and completion message.

The centre line sensor changed from 928 to 44, while the leftmost line sensor changed from 60 to 911. Front distance changed from 1969 mm to 472 mm. The simulator reported zero collisions and an average black-line distance of 0.3 mm. These readings do not measure heading or prove a 90-degree turn.

See [V3 source](../experiments/turn_calibration_v3.cpp) and [V3 results](experiments/turn-calibration-v3.md).

### V4 — Strongest line-sensor response

Map 1, seed 1, motor command (+15, -15), 0.05-second sampling, 10 samples (0.50 seconds). The program recorded all five line sensors and identified the strongest reading at each sample.

The strongest sensor changed from index 2 at the start, to index 1 during the middle samples, and index 0 near the end. The front distance changed from 1969 mm to 472 mm. The simulator reported zero collisions and an average black-line distance of 0.3 mm.

This is evidence of a changing sensor response during the motor command, not a measurement of heading. It does not establish a 90-degree turn.

See [V4 source](../experiments/turn_calibration_v4.cpp) and [V4 results](experiments/turn-calibration-v4.md).

### V5 — Adaptive line detection

Map 1, seed 1, motor command (+15, -15), 0.05-second sampling, maximum duration 1.0 second. The program stopped when sensor 0 was strongest with a value of at least 800 for two consecutive samples. It confirmed readings of 915 at 0.40 seconds and 902 at 0.45 seconds, then stopped the motors. This confirms the detection condition in one run only; it does not measure heading or validate a 90-degree turn.

See [V5 source](../experiments/turn_calibration_v5.cpp) and [V5 results](experiments/turn-calibration-v5.md).

### V6 — Reverse-direction line detection

Map 1, seed 1, motor command (-15, +15), 0.05-second sampling, maximum duration 1.0 second. The target was sensor 4, with a threshold of 800 and two consecutive confirmations. The strongest sensor progressed from index 2 to index 3 and then index 4. Sensor 4 returned 914 at 0.40 seconds and 902 at 0.45 seconds, satisfying the stop condition. The simulator reported zero collisions and an average black-line distance of 0.3 mm. This is one successful calibration run; it does not measure heading or verify a 90-degree turn.

See [V6 source](../experiments/turn_calibration_v6.cpp) and [V6 results](experiments/turn-calibration-v6.md).

### V7 — Full sensor capture

Map 1, seed 1, motor command (-15, +15), 0.05-second sampling, 0.50-second duration. The program recorded all five line sensors at each sample. The strongest sensor sequence was 2 at 0.05–0.10 seconds, 3 at 0.15–0.35 seconds, and 4 at 0.40–0.50 seconds. The simulator reported zero collisions and an average black-line distance of 0.3 mm. This is a single calibration run and does not measure heading or verify a 90-degree turn.

See [V7 source](../experiments/turn_calibration_v7.cpp) and [V7 results](experiments/turn-calibration-v7.md).

### V8 — Weighted sensor position analysis

Map 1, seed 1, motor command (-15, +15), 0.05-second sampling, 0.50-second duration. The program calculated a weighted average of sensor indices 0 through 4 using the five raw line-sensor readings. The weighted value increased from 2.072 at 0.05 seconds to 3.483 at 0.50 seconds, indicating that the combined sensor response shifted toward sensor 4.

The simulator reported zero collisions and an average black-line distance of 0.3 mm. The result is a weighted sensor-array index, not a world coordinate or heading measurement. It is one calibration run and does not verify a 90-degree turn or establish repeatability.

See [V8 source](../experiments/turn_calibration_v8.cpp) and [V8 results](experiments/turn-calibration-v8.md).



### V9 — Sensor position stabilization

Map 1, seed 1, motor command (-15, +15), 0.05-second sampling, 0.50-second duration, and a three-sample moving-average window. At each sample, the program calculated a raw weighted average of the five sensor indices and compared it with the mean of the most recent three valid raw values.

The raw weighted position increased from 2.072 to 3.483. The smoothed position increased from 2.072 to 3.406; at the final sample it was 0.077 below the raw value. This demonstrates smoothing and its associated lag in one run. The simulator reported zero collisions and an average black-line distance of 0.3 mm.

The weighted value is a sensor-array index, not a world coordinate or heading measurement. This single calibration run does not establish repeatability, validate a navigation controller, or verify a 90-degree turn. A score of 0/100 is expected because the calibration program did not report a line or complete lap checkpoints.

See [V9 source](../experiments/turn_calibration_v9.cpp) and [V9 results](experiments/turn-calibration-v9.md).
\n

### V10 — Adaptive sensor stabilization

Map 1, seed 1, motor command (-15, +15), 0.05-second sampling, and 0.50-second duration. The program compared raw weighted sensor position, a three-sample moving average, and adaptive exponential smoothing. The adaptive coefficient was 0.25 for smaller changes and 0.75 when the difference from the current adaptive estimate reached 0.30 sensor-index units.

At 0.50 seconds, raw position was 3.483, moving average was 3.406, and adaptive position was 3.377. The simulator reported zero collisions and an average black-line distance of 0.3 mm. This is one calibration run; it does not establish repeatability or validate a navigation controller.

The weighted value is a sensor-array index, not a world coordinate or heading. The experiment does not measure turn angle or verify a 90-degree turn. A score of 0/100 is expected because the calibration program did not report a line or complete lap checkpoints.

See [V10 source](../experiments/turn_calibration_v10.cpp) and [V10 results](experiments/turn-calibration-v10.md).
\n### V11 — Sensor quality diagnostics

V11 extends the V10 comparison with validation of each five-sensor frame. Readings outside 0–1000 and frames with a zero total are rejected and counted. Valid frames are logged with all five readings, strongest sensor, signal sum, raw weighted sensor index, three-sample moving average, and adaptive exponential estimate.

A provisional quality index is also logged from normalized total signal and peak signal strength. It is an uncalibrated diagnostic heuristic, not a probability or validated confidence score, and must not be used as a control threshold until calibrated against known simulator situations. The V11 experiment uses the same short (-15, +15) calibration command and does not validate turning, lap completion, heading, or line reporting.

See [V11 source](../experiments/turn_calibration_v11.cpp) and [V11 results](experiments/turn-calibration-v11.md).

## Development sequence

1. Preserve an untouched copy of the original starter program.
2. Add one algorithm at a time.
3. Test sensor readings and coordinate assumptions in the simulator.
4. Compare both turn directions under controlled conditions.
5. Verify corner turning and lap completion separately from line fitting.
6. Integrate box detection only after sensor offsets and thresholds are measured.
7. Record the map, seed, score, and output for each experiment.

## Line fitting

The reusable neuronix::fit_line function estimates y = m*x + c from measured points. It is independent of the RoboLabs API and can be tested locally with CMake.

Filtering, coordinate conversion, and sample selection belong in the RoboLabs integration layer.
