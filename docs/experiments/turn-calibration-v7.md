# V7 — Full Sensor Capture Experiment

## Objective

Capture all five line-sensor readings during the reverse-direction differential motor command. Unlike V6, which printed only the strongest sensor, V7 records the complete sensor array at each sample.

## Configuration

- Map: `practice_easy` (map 1)
- Seed: 1
- Motor command: left `-15`, right `+15`
- Sampling interval: 0.05 seconds
- Test duration: 0.50 seconds
- Sensor order: 0 (leftmost) through 4 (rightmost)

## Full sensor readings

| Time (s) | S0 | S1 | S2 | S3 | S4 | Strongest |
|---:|---:|---:|---:|---:|---:|---:|
| 0.05 | 66 | 76 | 922 | 215 | 44 | 2 |
| 0.10 | 59 | 71 | 855 | 474 | 55 | 2 |
| 0.15 | 66 | 73 | 601 | 746 | 48 | 3 |
| 0.20 | 70 | 76 | 307 | 952 | 54 | 3 |
| 0.25 | 68 | 68 | 50 | 966 | 188 | 3 |
| 0.30 | 53 | 76 | 56 | 952 | 463 | 3 |
| 0.35 | 70 | 65 | 54 | 839 | 725 | 3 |
| 0.40 | 61 | 79 | 53 | 556 | 914 | 4 |
| 0.45 | 48 | 75 | 39 | 288 | 902 | 4 |
| 0.50 | 57 | 68 | 44 | 67 | 900 | 4 |

## Observations

The strongest-sensor sequence was:

`2 → 3 → 4`

- At 0.05–0.10 seconds, sensor 2 was strongest.
- At 0.15–0.35 seconds, sensor 3 was strongest.
- At 0.40–0.50 seconds, sensor 4 was strongest.

The readings show a gradual transfer of the strongest line response across the sensor array during this test.

## Simulator result

- Score: 0/100 — expected for a calibration-only program that did not report the reference line or complete a lap.
- Checkpoints: 0/5.
- Average distance from black line: 0.3 mm.
- Collisions: 0.
- Simulator end time: 0.50 seconds.
- Reference line: `y = -0.4565 x + 1743.2`.

## Comparison with V6

V6 used the same motor command and target-side hypothesis, but printed only the strongest sensor. V7 confirms the same progression with the complete five-sensor readings and shows how the response shifts from sensor 2 through sensor 3 to sensor 4.

## Limitations

This is one run on `practice_easy`, seed 1. The readings do not measure robot heading, wheel rotation, or exact turn angle. They do not prove a 90-degree turn or establish a competition-ready controller. Repeated tests and tests under other arena conditions are still required.

## Conclusion

V7 successfully captured all five line sensors over the 0.50-second reverse-direction test. The complete readings provide a stronger dataset for subsequent sensor-transition analysis.
