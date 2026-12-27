#include "robot.h"
#include <cstdio>

const int MAP = 1;
const int SEED = 1;

const double TURN_POWER = 15.0;
const double SAMPLE_INTERVAL = 0.05;
const double TEST_DURATION = 0.50;

double calculate_weighted_position(
    int s0, int s1, int s2, int s3, int s4
) {
    double total = s0 + s1 + s2 + s3 + s4;
    if (total <= 0.0) return -1.0;

    double weighted_sum =
        0.0 * s0 + 1.0 * s1 + 2.0 * s2 +
        3.0 * s3 + 4.0 * s4;

    return weighted_sum / total;
}

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);
    robot.stop();

    printf("\n");
    printf("########################################\n");
    printf("#          NEURONIX ROBOTICS           #\n");
    printf("#          CALIBRATION V8              #\n");
    printf("#          WEIGHTED SENSOR ANALYSIS    #\n");
    printf("########################################\n");

    printf("\nStarting weighted sensor test...\n");
    printf("Motor command: -15, +15\n\n");

    robot.set_motors(-TURN_POWER, TURN_POWER);

    while (robot.time() < TEST_DURATION) {
        robot.wait(SAMPLE_INTERVAL);

        int s0 = robot.read_line(0);
        int s1 = robot.read_line(1);
        int s2 = robot.read_line(2);
        int s3 = robot.read_line(3);
        int s4 = robot.read_line(4);

        double position =
            calculate_weighted_position(s0, s1, s2, s3, s4);

        printf(
            "[Time: %.2f s] "
            "Sensors: %4d %4d %4d %4d %4d "
            "| Weighted position: %.3f\n",
            robot.time(), s0, s1, s2, s3, s4, position
        );
    }

    robot.stop();
    robot.beep();
    printf("\nV8 WEIGHTED SENSOR TEST COMPLETE\n");
}
