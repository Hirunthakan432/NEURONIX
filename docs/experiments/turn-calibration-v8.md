# Turn Calibration V8 — Weighted Sensor Position Analysis

## Configuration

- Map: 1 (practice_easy)
- Seed: 1
- Motor command: (-15, +15)
- Sampling interval: 0.05 seconds
- Test duration: 0.50 seconds
- Sensor indices: 0 through 4, left to right

## Method

The program reads all five line sensors and calculates a weighted average of their indices. The resulting value summarizes where the combined sensor response is concentrated across the sensor array. It is a sensor-array index, not a world coordinate or heading measurement.

## Recorded output

| Time (s) | Sensor 0 | Sensor 1 | Sensor 2 | Sensor 3 | Sensor 4 | Weighted position |
|---:|---:|---:|---:|---:|---:|---:|
| 0.05 | 66 | 76 | 922 | 215 | 44 | 2.072 |
| 0.10 | 59 | 71 | 855 | 474 | 55 | 2.261 |
| 0.15 | 66 | 73 | 601 | 746 | 48 | 2.415 |
| 0.20 | 70 | 76 | 307 | 952 | 54 | 2.578 |
| 0.25 | 68 | 68 | 50 | 966 | 188 | 2.849 |
| 0.30 | 53 | 76 | 56 | 952 | 463 | 3.060 |
| 0.35 | 70 | 65 | 54 | 839 | 725 | 3.189 |
| 0.40 | 61 | 79 | 53 | 556 | 914 | 3.313 |
| 0.45 | 48 | 75 | 39 | 288 | 902 | 3.421 |
| 0.50 | 57 | 68 | 44 | 67 | 900 | 3.483 |

## Result

The weighted sensor position increased from 2.072 to 3.483. The strongest sensor response moved across the array from sensor 2 toward sensor 4. This is consistent with the sensor-response transition observed in V7.

The simulator reported:
- 0 collisions
- Average distance from the black line: 0.3 mm
- Test duration: 0.50 seconds
- Score: 0/100

The zero score is expected for this calibration-only program: it did not complete a lap or call robot.report_line(m, c).

## Interpretation and limitations

The weighted value provides a smoother summary than selecting only the strongest sensor. This single run demonstrates the calculation against the captured readings; it does not establish repeatability, a calibrated physical position, robot heading, or a 90-degree turn. The calculation also assumes larger raw readings indicate stronger line response, as observed in this simulator output.

Reference line for this map and seed: y = -0.4565x + 1743.2.

## Next step

Repeat the same test several times and compare the weighted-position curves. Then evaluate a line-following controller separately, with a safety stop and measured performance criteria.
