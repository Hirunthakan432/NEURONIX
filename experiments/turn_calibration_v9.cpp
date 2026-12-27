#include "robot.h"
#include <cstdio>

const int MAP = 1;
const int SEED = 1;

const double TURN_POWER = 15.0;
const double SAMPLE_INTERVAL = 0.05;
const double TEST_DURATION = 0.50;

const int WINDOW_SIZE = 3;

double calculate_weighted_position(
    int s0, int s1, int s2, int s3, int s4
) {
    double total = s0 + s1 + s2 + s3 + s4;

    if (total <= 0.0) return -1.0;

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

    double history[WINDOW_SIZE] = {0.0, 0.0, 0.0};
    int history_count = 0;
    int history_index = 0;

    printf("\n");
    printf("########################################\n");
    printf("#          NEURONIX ROBOTICS           #\n");
    printf("#          CALIBRATION V9              #\n");
    printf("#          POSITION STABILIZATION      #\n");
    printf("########################################\n");

    printf("\nStarting V9 stabilization test...\n");
    printf("Motor command: -15, +15\n\n");

    robot.set_motors(-TURN_POWER, TURN_POWER);

    while (robot.time() < TEST_DURATION) {
        robot.wait(SAMPLE_INTERVAL);

        int s0 = robot.read_line(0);
        int s1 = robot.read_line(1);
        int s2 = robot.read_line(2);
        int s3 = robot.read_line(3);
        int s4 = robot.read_line(4);

        double raw_position =
            calculate_weighted_position(s0, s1, s2, s3, s4);

        if (raw_position >= 0.0) {
            history[history_index] = raw_position;
            history_index = (history_index + 1) % WINDOW_SIZE;

            if (history_count < WINDOW_SIZE) {
                history_count++;
            }
        }

        double smoothed_position = 0.0;

        for (int i = 0; i < history_count; i++) {
            smoothed_position += history[i];
        }

        if (history_count > 0) {
            smoothed_position /= history_count;
        } else {
            smoothed_position = -1.0;
        }

        printf(
            "[Time: %.2f s] "
            "Raw: %.3f | Smoothed: %.3f | Samples: %d\n",
            robot.time(),
            raw_position,
            smoothed_position,
            history_count
        );
    }

    robot.stop();
    robot.beep();

    printf("\nV9 POSITION STABILIZATION COMPLETE\n");
}
