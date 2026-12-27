# NEURONIX RoboLabs Phase 1 - Integrated Attempt V1

Source: [experiments/robolabs_competition_v1.cpp](../experiments/robolabs_competition_v1.cpp)

## Included
- Five-sensor weighted line-position calculation.
- Proportional steering with a right-wall fallback.
- Front-distance corner stopping and a timed/line-reacquisition left-turn attempt.
- Left-sensor box interval detection.
- Approximate box-centre coordinate estimation.
- Least-squares regression for y = m*x + c.
- Final robot.report_line(m, c) submission.

## Configuration
- Practice map: 1
- Seed: 1
- Arena side: 2400 mm
- Loop interval: 20 ms

## Validation status
This is an experimental integrated implementation, not a verified competition solution. It has not yet been confirmed by a simulator run.

The turn timeout and line-reacquisition thresholds need testing. The box Y-coordinate formula is an initial estimate and needs comparison with simulator ground truth. The line sensor threshold and proportional gain also need tuning.

A successful compile, complete lap, four-box detection, and final score have not yet been demonstrated.

## Next validation
Run on practice map 1, seed 1. Record the full output, including checkpoint count, collision count, box coordinates, reported line, and score. Tune from measured results rather than assuming a 100/100 score.
