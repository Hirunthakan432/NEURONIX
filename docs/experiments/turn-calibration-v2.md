# Turn Calibration v2 — Right rotation

- Map: `practice_easy` (map 1)
- Seed: 1
- Motor command: `(25, -25)`
- Sampling interval: 0.10 s
- Samples: 20
- Command duration: 2.0 s
- Observation from the operator: the robot rotates almost in place.
- Collisions: 0
- Competition score: 0/100 (expected for a calibration-only program; it does not complete checkpoints or call `report_line`).

## Recorded output

```text
[  0.00 s] [robot] front 1969  left 2184  right  184  line  60  60 928  76  60
[  0.10 s] [Time: 0.10 s] Line:   59  730  608   57   55 | Front: 1957 | Left: 2203 | Right:  176
[  0.20 s] [Time: 0.20 s] Line:  551  953   40   59   54 | Front:  822 | Left: 2255 | Right:  167
[  0.30 s] [Time: 0.30 s] Line:  907  128   56   59   56 | Front:  492 | Left: 1161 | Right:  161
[  0.40 s] [Time: 0.40 s] Line:  214   79   53   64   65 | Front:  335 | Left: 1585 | Right:  157
[  0.50 s] [Time: 0.50 s] Line:   57   68   44   67   51 | Front:  246 | Left: 2500 | Right:  156
[  0.60 s] [Time: 0.60 s] Line:   54   65   61   73   55 | Front:  188 | Left: 2500 | Right:  158
[  0.70 s] [Time: 0.70 s] Line:   57   65   38   55   61 | Front:  149 | Left: 2500 | Right:  165
[  0.80 s] [Time: 0.80 s] Line:   69   69   47   55   58 | Front:  121 | Left: 2500 | Right:  177
[  0.90 s] [Time: 0.90 s] Line:   67   79   54   52   66 | Front:  101 | Left: 1730 | Right:  198
[  1.00 s] [robot] front   87  left 1058  right  236  line  65  63  38  66  67
[  1.00 s] [Time: 1.00 s] Line:   65   63   38   66   67 | Front:   87 | Left: 1058 | Right:  236
[  1.10 s] [Time: 1.10 s] Line:   68   67   56   58   67 | Front:   77 | Left: 2165 | Right:  306
[  1.20 s] [Time: 1.20 s] Line:   60   81   40   72   45 | Front:   70 | Left: 2109 | Right:  313
[  1.30 s] [Time: 1.30 s] Line:   67   60   44   55   61 | Front:   66 | Left: 2083 | Right:  296
[  1.40 s] [Time: 1.40 s] Line:   49   74   45   64   50 | Front:   65 | Left: 2086 | Right:  282
[  1.50 s] [Time: 1.50 s] Line:   46   59   60   72   52 | Front:  67 | Left:  721 | Right:  273
[  1.60 s] [Time: 1.60 s] Line:   65   81   56   73   57 | Front:  72 | Left:  393 | Right:  268
[  1.70 s] [Time: 1.70 s] Line:   69   79   48   55   56 | Front:  79 | Left:  277 | Right:  266
[  1.80 s] [Time: 1.80 s] Line:   58   62   44   60   52 | Front:  91 | Left:  221 | Right:  269
[  1.90 s] [Time: 1.90 s] Line:   66   69   56   76   44 | Front: 107 | Left: 190 | Right: 277
[  2.00 s] [Time: 2.00 s] Line:   47   73   54   61   65 | Front: 129 | Left: 172 | Right: 291
[  2.00 s] RIGHT ROTATION TEST FINISHED
[  2.00 s] FINAL SENSOR READINGS
[  2.00 s] Line: 47 73 54 61 65 | Front: 129 | Left: 172 | Right: 291
[  2.00 s] YOUR SCORE: 0.0 / 100
[  2.00 s] Line answer 0/40: no call to report_line
[  2.00 s] Full lap 0/25: 0 of 5 checkpoints
[  2.00 s] On the line: 0.7 mm average
[  2.00 s] Time bonus: 0/5
[  2.00 s] No crashes: 0/10; 0 collisions
[  2.00 s] Correct line: y = -0.4565 x + 1743.2
```

## Interpretation

The operator observed near-in-place rotation. The distance sensors changed substantially during the test, but these readings alone do not provide an angle measurement. The experiment does not establish a 90-degree turn duration.

## Source

See [the v2 calibration program](../../experiments/turn_calibration_v2.cpp).
