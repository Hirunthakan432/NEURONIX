# V6 — Reverse-Direction Line Detection Experiment

## Objective

Test the opposite differential motor command from V5 and check whether the rightmost line sensor (index 4) becomes the strongest sensor above the threshold for two consecutive samples.

## Configuration

- Map: `practice_easy` (map 1)
- Seed: 1
- Motor command: left `-15`, right `+15`
- Sampling interval: 0.05 seconds
- Maximum duration: 1.0 second
- Target sensor: index 4
- Threshold: 800
- Required consecutive confirmations: 2

## Recorded readings

| Time (s) | Strongest sensor | Reading |
|---:|---:|---:|
| 0.05 | 2 | 922 |
| 0.10 | 2 | 855 |
| 0.15 | 3 | 746 |
| 0.20 | 3 | 952 |
| 0.25 | 3 | 966 |
| 0.30 | 3 | 952 |
| 0.35 | 3 | 839 |
| 0.40 | 4 | 914 |
| 0.45 | 4 | 902 |

## Detection result

The detector received two consecutive qualifying readings from target sensor 4:

1. At 0.40 seconds: sensor 4, value 914.
2. At 0.45 seconds: sensor 4, value 902.

The program reported `Reverse target response detected.`, reached confirmation count 2, and stopped the motors at 0.45 seconds. The 1.0-second timeout was not reached.

## Simulator result

- Score: 0/100 — expected for a calibration-only program that did not report the reference line or complete a lap.
- Checkpoints: 0/5.
- Average distance from black line: 0.3 mm.
- Collisions: 0.
- Simulator end time: 0.45 seconds.
- Reference line: `y = -0.4565 x + 1743.2`.

## Interpretation

The sensor response progressed from index 2 to index 3 and then index 4. The two consecutive readings from sensor 4 satisfied the detector's stop condition in this run.

Compared with V5, the opposite motor command produced the opposite-side target response in this test:
- V5: motor command `(+15, -15)`, target sensor 0.
- V6: motor command `(-15, +15)`, target sensor 4.

This is evidence from one run per direction. It does not establish that the robot completed an exact 90-degree turn or that the detector is robust across repeated runs.

## Limitations and next validation

The strongest-sensor-only output does not show the other four sensor values at each sample. Future tests should record all five readings, repeat each direction, and compare the transition timing. The available API does not expose heading, encoders, or a compass, so an exact turn angle cannot be verified from these readings.

## Conclusion

V6 successfully demonstrated the sensor-4 threshold-and-confirmation condition for this run. Keep it as a calibration experiment, not yet as a competition-ready turning controller.
