#include "robot.h"
#include <cstdio>

const int MAP = 1;
const int SEED = 1;

const double TURN_POWER = 15.0;
const double SAMPLE_INTERVAL = 0.05;
const double TEST_DURATION = 0.50;

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);
    robot.stop();

    printf("\n");
    printf("########################################\n");
    printf("#          NEURONIX ROBOTICS           #\n");
    printf("#          CALIBRATION V7              #\n");
    printf("#          FULL SENSOR CAPTURE         #\n");
    printf("########################################\n");

    printf("\nSensor order: 0  1  2  3  4\n");
    printf("Starting reverse-direction test...\n\n");

    robot.set_motors(-TURN_POWER, TURN_POWER);

    while (robot.time() < TEST_DURATION) {
        robot.wait(SAMPLE_INTERVAL);

        int s0 = robot.read_line(0);
        int s1 = robot.read_line(1);
        int s2 = robot.read_line(2);
        int s3 = robot.read_line(3);
        int s4 = robot.read_line(4);

        int strongest = 0;
        int strongest_value = s0;

        if (s1 > strongest_value) {
            strongest = 1;
            strongest_value = s1;
        }

        if (s2 > strongest_value) {
            strongest = 2;
            strongest_value = s2;
        }

        if (s3 > strongest_value) {
            strongest = 3;
            strongest_value = s3;
        }

        if (s4 > strongest_value) {
            strongest = 4;
            strongest_value = s4;
        }

        printf(
            "[Time: %.2f s] "
            "Sensors: %4d %4d %4d %4d %4d "
            "| Strongest: %d (%d)\n",
            robot.time(),
            s0, s1, s2, s3, s4,
            strongest, strongest_value
        );
    }

    robot.stop();
    robot.beep();

    printf("\nV7 SENSOR CAPTURE COMPLETE\n");
}
