# Turn Calibration V10 — Adaptive Sensor Stabilization

## Objective

Compare three ways of processing the five line-sensor readings:
1. Raw weighted sensor position.
2. A three-sample moving average.
3. Adaptive exponential smoothing, which uses a larger smoothing coefficient when the difference between the raw reading and the current adaptive estimate reaches a threshold.

## Configuration

- Map: 1 (`practice_easy`)
- Seed: 1
- Motor command: `(-15, +15)`
- Sampling interval: 0.05 seconds
- Test duration: 0.50 seconds
- Moving-average window: 3 samples
- Change threshold: 0.30 sensor-index units
- Alpha for smaller changes: 0.25
- Alpha for larger changes: 0.75

## Adaptive calculation

`adaptive_new = alpha * raw + (1 - alpha) * adaptive_previous`

The program starts with the first valid raw value. On subsequent samples, it selects alpha 0.75 when the absolute difference between the raw value and current adaptive estimate is at least 0.30; otherwise it uses alpha 0.25.

## Simulator results

| Time (s) | Raw | Moving average | Adaptive | Alpha |
|---:|---:|---:|---:|---:|
| 0.05 | 2.072 | 2.072 | 2.072 | 0.25 |
| 0.10 | 2.261 | 2.166 | 2.119 | 0.25 |
| 0.15 | 2.415 | 2.249 | 2.193 | 0.25 |
| 0.20 | 2.578 | 2.418 | 2.482 | 0.75 |
| 0.25 | 2.849 | 2.614 | 2.757 | 0.75 |
| 0.30 | 3.060 | 2.829 | 2.984 | 0.75 |
| 0.35 | 3.189 | 3.033 | 3.035 | 0.25 |
| 0.40 | 3.313 | 3.187 | 3.105 | 0.25 |
| 0.45 | 3.421 | 3.307 | 3.342 | 0.75 |
| 0.50 | 3.483 | 3.406 | 3.377 | 0.25 |

## Results and interpretation

- Raw weighted position increased from 2.072 to 3.483.
- Moving average increased from 2.072 to 3.406.
- Adaptive estimate increased from 2.072 to 3.377.
- The adaptive coefficient changed to 0.75 at 0.20, 0.25, 0.30, and 0.45 seconds; it was 0.25 at the other samples.
- At the final sample, the adaptive estimate was 0.106 below the raw value.
- The simulator reported zero collisions and an average black-line distance of 0.3 mm.
- Run duration was 0.50 seconds.

The adaptive estimate reacted faster than the moving average during some larger changes, while remaining smoother than the raw signal. This is a single calibration run, not evidence of repeatability or a validated navigation controller.

## Limitations

The weighted value is an index across the five line sensors, not a world coordinate or robot heading. This experiment does not measure turn angle or verify a 90-degree turn. The score of 0/100 is expected because this calibration program did not call `robot.report_line(m, c)` or complete lap checkpoints. The simulator's reference line was `y = -0.4565 x + 1743.2`.

## Source

See [`experiments/turn_calibration_v10.cpp`](../../experiments/turn_calibration_v10.cpp).
