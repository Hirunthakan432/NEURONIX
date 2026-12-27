#include "robot.h"
#include <cstdio>
#include <cmath>

const int MAP = 1;
const int SEED = 1;

const double TURN_POWER = 15.0;
const double SAMPLE_INTERVAL = 0.05;
const double TEST_DURATION = 0.50;

const int WINDOW_SIZE = 3;

// Adaptive smoothing thresholds
const double CHANGE_THRESHOLD = 0.30;
const double ALPHA_SMALL = 0.25;
const double ALPHA_LARGE = 0.75;

double calculate_position(
    int s0, int s1, int s2, int s3, int s4
) {
    double total = s0 + s1 + s2 + s3 + s4;

    if (total <= 0.0)
        return -1.0;

    double weighted =
        0.0 * s0 +
        1.0 * s1 +
        2.0 * s2 +
        3.0 * s3 +
        4.0 * s4;

    return weighted / total;
}

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);
    robot.stop();

    double history[WINDOW_SIZE] = {};
    int count = 0;
    int index = 0;

    double adaptive_position = -1.0;

    printf("\n");
    printf("########################################\n");
    printf("#          NEURONIX ROBOTICS           #\n");
    printf("#          CALIBRATION V10             #\n");
    printf("#          ADAPTIVE STABILIZATION      #\n");
    printf("########################################\n");

    printf("\nStarting V10 test...\n");
    printf("Motor command: -15, +15\n\n");

    robot.set_motors(-TURN_POWER, TURN_POWER);

    while (robot.time() < TEST_DURATION) {
        robot.wait(SAMPLE_INTERVAL);

        int s0 = robot.read_line(0);
        int s1 = robot.read_line(1);
        int s2 = robot.read_line(2);
        int s3 = robot.read_line(3);
        int s4 = robot.read_line(4);

        double raw = calculate_position(
            s0, s1, s2, s3, s4
        );

        if (raw < 0.0)
            continue;

        // Three-sample moving average
        history[index] = raw;
        index = (index + 1) % WINDOW_SIZE;

        if (count < WINDOW_SIZE)
            count++;

        double moving_average = 0.0;

        for (int i = 0; i < count; i++)
            moving_average += history[i];

        moving_average /= count;

        // Adaptive exponential smoothing
        double alpha = ALPHA_SMALL;

        if (adaptive_position < 0.0) {
            adaptive_position = raw;
        } else {
            double change = std::fabs(
                raw - adaptive_position
            );

            if (change >= CHANGE_THRESHOLD)
                alpha = ALPHA_LARGE;

            adaptive_position =
                alpha * raw +
                (1.0 - alpha) * adaptive_position;
        }

        printf(
            "[Time: %.2f s] "
            "Raw: %.3f | "
            "Average: %.3f | "
            "Adaptive: %.3f | "
            "Alpha: %.2f\n",
            robot.time(),
            raw,
            moving_average,
            adaptive_position,
            alpha
        );
    }

    robot.stop();
    robot.beep();

    printf("\nV10 ADAPTIVE STABILIZATION COMPLETE\n");
}
