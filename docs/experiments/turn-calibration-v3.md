# Turn Calibration v3 — Controlled right-turn test

## Intended configuration

- Map: `practice_easy` (map 1)
- Seed: 1
- Motor command: `(15, -15)`
- Sampling interval: 0.05 s
- Samples: 10
- Intended command duration: 0.50 s

## Status: awaiting a valid run

The latest output supplied after the V3 code was shared actually matches the V2 experiment: it contains 0.10-second samples through 2.00 seconds and the V2 completion messages. It is therefore **not recorded as V3 results**.

Run [the V3 calibration program](../../experiments/turn_calibration_v3.cpp) and replace this note with the actual output once the header, sampling interval, and final time confirm V3.

## Important limitation

This is a short open-loop sensor-capture experiment. It does not measure heading or verify a 90-degree turn. Its calibration-only score is not a navigation performance result.
