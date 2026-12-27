# Turn Calibration V4 — Line Response Test

## Configuration

- Map: `practice_easy` (map 1)
- Seed: 1
- Motor command: left `+15`, right `-15`
- Sampling interval: 0.05 seconds
- Samples: 10
- Test duration: 0.50 seconds
- Purpose: record the strongest of the five line sensors while applying a short differential motor command.

## Recorded output

| Time (s) | Sensor 0 | Sensor 1 | Sensor 2 | Sensor 3 | Sensor 4 | Strongest |
|---:|---:|---:|---:|---:|---:|---|
| 0.00 | 66 | 65 | 923 | 56 | 45 | 2 (923) |
| 0.05 | 66 | 212 | 922 | 76 | 44 | 2 (922) |
| 0.10 | 59 | 480 | 855 | 57 | 55 | 2 (855) |
| 0.15 | 66 | 747 | 601 | 59 | 48 | 1 (747) |
| 0.20 | 70 | 953 | 307 | 59 | 54 | 1 (953) |
| 0.25 | 201 | 945 | 50 | 73 | 56 | 1 (945) |
| 0.30 | 463 | 953 | 56 | 59 | 56 | 1 (953) |
| 0.35 | 747 | 825 | 54 | 65 | 52 | 1 (825) |
| 0.40 | 915 | 562 | 53 | 64 | 65 | 0 (915) |
| 0.45 | 902 | 293 | 39 | 66 | 53 | 0 (902) |
| 0.50 | 911 | 68 | 44 | 67 | 51 | 0 (911) |

## Distance sensor observations

| Time (s) | Front (mm) | Left (mm) | Right (mm) |
|---:|---:|---:|---:|
| 0.00 | 1969 | 2184 | 184 |
| 0.05 | 1969 | 2187 | 182 |
| 0.10 | 1973 | 2194 | 178 |
| 0.15 | 1978 | 2204 | 175 |
| 0.20 | 1407 | 2216 | 173 |
| 0.25 | 1095 | 2231 | 170 |
| 0.30 | 877 | 2249 | 168 |
| 0.35 | 733 | 2269 | 165 |
| 0.40 | 621 | 1135 | 163 |
| 0.45 | 540 | 1150 | 162 |
| 0.50 | 472 | 1167 | 160 |

## Interpretation

The strongest line response moved from sensor 2 at the start, to sensor 1 in the middle, and sensor 0 near the end. This shows a clear shift in which sensor detects the strongest line signal during the short motor command.

The front distance decreased from 1969 mm to 472 mm. The left distance changed from 2184 mm to 1167 mm, while the right distance changed from 184 mm to 160 mm.

These are sensor observations only. The simulator API available to this project does not expose heading or direct coordinates, so this run does not establish the exact rotation angle and does not validate a 90-degree turn.

## Simulator result

- Score: 0/100 — expected for this calibration-only run; no line report was submitted and no lap was completed.
- Checkpoints: 0/5.
- Average distance from black line: 0.3 mm.
- Collisions: 0.
- Runtime: 0.5 seconds; ended early by design.
- Reference line shown by simulator: `y = -0.4565x + 1743.2`.

## Conclusion

V4 records the line-sensor response at a 0.05-second interval and identifies the strongest sensor at each sample. The sequence 2 → 1 → 0 is useful for developing a future line-based turn detector, but a separate validation method is needed before treating any turn as a measured 90-degree turn.
