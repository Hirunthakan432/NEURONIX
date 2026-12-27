# Turn Calibration v3 — Controlled right-turn test

## Configuration

- Map: `practice_easy` (map 1)
- Seed: 1
- Motor command: `(15, -15)`
- Sampling interval: 0.05 s
- Samples: 10
- Command duration: 0.50 s

## Result: run confirmed

The simulator output confirms the V3 header, 0.05-second sampling, final sample at 0.50 seconds, and `V3 CALIBRATION COMPLETE`.

### Sensor readings

| Time (s) | Line 0 | Line 1 | Line 2 | Line 3 | Line 4 | Front (mm) | Left (mm) | Right (mm) |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 0.00 | 60 | 60 | 928 | 76 | 60 | 1969 | 2184 | 184 |
| 0.05 | 66 | 212 | 922 | 76 | 44 | 1969 | 2187 | 182 |
| 0.10 | 59 | 480 | 855 | 57 | 55 | 1973 | 2194 | 178 |
| 0.15 | 66 | 747 | 601 | 59 | 48 | 1978 | 2204 | 175 |
| 0.20 | 70 | 953 | 307 | 59 | 54 | 1407 | 2216 | 173 |
| 0.25 | 201 | 945 | 50 | 73 | 56 | 1095 | 2231 | 170 |
| 0.30 | 463 | 953 | 56 | 59 | 56 | 877 | 2249 | 168 |
| 0.35 | 747 | 825 | 54 | 65 | 52 | 733 | 2269 | 165 |
| 0.40 | 915 | 562 | 53 | 64 | 65 | 621 | 1135 | 163 |
| 0.45 | 902 | 293 | 39 | 66 | 53 | 540 | 1150 | 162 |
| 0.50 | 911 | 68 | 44 | 67 | 51 | 472 | 1167 | 160 |

### Observations

- The centre line sensor (index 2) changed from 928 initially to 44 at the end.
- The leftmost line sensor (index 0) changed from 60 to 911.
- Front distance changed from 1969 mm to 472 mm.
- Left distance changed from 2184 mm to 1167 mm.
- Right distance changed from 184 mm to 160 mm.
- The simulator reported 0 collisions.
- The simulator reported an average distance from the black line of 0.3 mm.

### Score report

- Total: 0.0 / 100
- Line answer: 0.0 / 40 — no call to `robot.report_line(m, c)`
- Full lap: 0.0 / 25 — 0 of 5 checkpoints
- On the line: 0.0 / 20 — reported average distance 0.3 mm
- Time bonus: 0.0 / 5 — 0.5 s
- No crashes: 0.0 / 10 — 0 collisions
- Reference line: `y = -0.4565 x + 1743.2`

The zero score is expected for this calibration-only program: it does not complete a lap or report a fitted line.

## Interpretation and limitations

The line-sensor pattern changed substantially during the short motor command. Distance readings also changed, especially the front and left sensors. These readings show a changing sensor view, but do not directly measure robot heading or prove a 90-degree turn.

V2 was visually observed by the operator to rotate almost in place. That observation should not automatically be treated as a measured V3 turn angle.

## Next step

Use further controlled tests and simulator observation to determine how reliably line sensors can identify a corner-turn completion condition. Do not treat the 0.50-second open-loop command as a validated corner-turn controller.
