# Turn Calibration V9 — Position Stabilization

## Objective

Compare the raw weighted position from the five line sensors with a three-sample moving average. The aim is to observe how smoothing reduces short-term changes while introducing some response delay.

## Configuration

- Map: 1 (`practice_easy`)
- Seed: 1
- Motor command: `(-15, +15)`
- Sampling interval: 0.05 seconds
- Test duration: 0.50 seconds
- Moving-average window: 3 valid samples
- Sensor indices: 0 through 4, left to right

## Calculation

The raw position is a weighted average of the five sensor indices:

`(0*s0 + 1*s1 + 2*s2 + 3*s3 + 4*s4) / (s0+s1+s2+s3+s4)`

The smoothed value is the arithmetic mean of the most recent three valid raw positions (or fewer during startup).

## Simulator output

| Time (s) | Raw | Smoothed | Samples |
|---:|---:|---:|---:|
| 0.05 | 2.072 | 2.072 | 1 |
| 0.10 | 2.261 | 2.166 | 2 |
| 0.15 | 2.415 | 2.249 | 3 |
| 0.20 | 2.578 | 2.418 | 3 |
| 0.25 | 2.849 | 2.614 | 3 |
| 0.30 | 3.060 | 2.829 | 3 |
| 0.35 | 3.189 | 3.033 | 3 |
| 0.40 | 3.313 | 3.187 | 3 |
| 0.45 | 3.421 | 3.307 | 3 |
| 0.50 | 3.483 | 3.406 | 3 |

## Results

- Raw weighted position increased from 2.072 to 3.483.
- Smoothed position increased from 2.072 to 3.406.
- At the final sample, smoothed position was 0.077 lower than raw position.
- The moving average damped the rate of change compared with the raw series.
- The simulator reported 0 collisions and an average distance of 0.3 mm from the black line.
- The run lasted 0.50 seconds.

## Interpretation and limitations

The three-sample moving average behaves as expected in this run: it makes the position signal change more gradually. This comes with lag when the underlying sensor response is moving consistently in one direction.

The reported position is a weighted index across the five-sensor array. It is not a world coordinate, robot heading, or measured turn angle. This single calibration run does not prove a 90-degree turn, controller robustness, or repeatability.

The 0/100 score is expected for this calibration-only test: it did not call `robot.report_line(m, c)` or complete any of the five lap checkpoints. The simulator's reference line was `y = -0.4565x + 1743.2`.

## Source

See [`experiments/turn_calibration_v9.cpp`](../../experiments/turn_calibration_v9.cpp).
