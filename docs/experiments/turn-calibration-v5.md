# V5 — Adaptive Line Detection Experiment

## Objective

Test a sensor-based stopping condition using the strongest of the five line sensors. The experiment commands a short differential motor movement and stops when the leftmost sensor (index 0) is strongest above a threshold for two consecutive samples.

## Configuration

- Map: `practice_easy` (map 1)
- Seed: 1
- Motor command: left `+15`, right `-15`
- Sampling interval: 0.05 seconds
- Maximum duration: 1.0 second
- Target sensor: index 0
- Threshold: 800
- Required consecutive confirmations: 2

## Recorded readings

| Time (s) | Strongest sensor | Reading |
|---:|---:|---:|
| 0.05 | 2 | 922 |
| 0.10 | 2 | 855 |
| 0.15 | 1 | 747 |
| 0.20 | 1 | 953 |
| 0.25 | 1 | 945 |
| 0.30 | 1 | 953 |
| 0.35 | 1 | 825 |
| 0.40 | 0 | 915 |
| 0.45 | 0 | 902 |

## Detection result

The detector received two consecutive qualifying readings from target sensor 0:

1. At 0.40 seconds: sensor 0, value 915.
2. At 0.45 seconds: sensor 0, value 902.

The program reported `Target line response detected.`, reached confirmation count 2, and stopped the motors at 0.45 seconds. The 1.0-second timeout was not reached.

## Simulator result

- Score: 0/100 — expected for a calibration-only program that did not report the reference line or complete a lap.
- Checkpoints: 0/5.
- Average distance from black line: 0.3 mm.
- Collisions: 0.
- Simulator end time: 0.45 seconds.
- Reference line: `y = -0.4565 x + 1743.2`.

## Interpretation and limitations

The sensor-based stopping condition worked in this run. The strongest sensor sequence progressed from index 2 to index 1 and then index 0, matching the trend observed in V4.

This is one successful simulator run, not proof of a reliable corner-turning algorithm. The sensor threshold and transition must be tested across repeated runs, both turn directions, and relevant arena conditions. The available API does not report heading, so the result does not establish a 90-degree turn.

## Conclusion

V5 demonstrates a working threshold-and-confirmation stopping condition for this particular test setup. Preserve it as an experiment until broader validation is complete.
