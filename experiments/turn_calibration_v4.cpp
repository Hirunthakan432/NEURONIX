#include "robot.h"
#include <cstdio>

const int MAP = 1;
const int SEED = 1;

const double TURN_POWER = 15.0;
const double SAMPLE_INTERVAL = 0.05;
const int TOTAL_SAMPLES = 10;

int strongest_line_sensor(Robot& robot) {
    int strongest_index = 0;
    int strongest_value = -1;

    for (int i = 0; i < 5; i++) {
        int value = robot.read_line(i);

        if (value > strongest_value) {
            strongest_value = value;
            strongest_index = i;
        }
    }

    return strongest_index;
}

void print_sensor_data(Robot& robot) {
    int values[5];

    printf("Line: ");

    for (int i = 0; i < 5; i++) {
        values[i] = robot.read_line(i);
        printf("%4d ", values[i]);
    }

    int strongest = 0;

    for (int i = 1; i < 5; i++) {
        if (values[i] > values[strongest]) {
            strongest = i;
        }
    }

    printf("| Strongest: %d (%d)",
        strongest, values[strongest]);

    printf(" | Front: %4d | Left: %4d | Right: %4d\n",
        robot.read_front(),
        robot.read_left(),
        robot.read_right()
    );
}

void test_line_response(Robot& robot) {
    printf("\n--- V4 LINE RESPONSE TEST ---\n");

    robot.set_motors(TURN_POWER, -TURN_POWER);

    for (int i = 0; i < TOTAL_SAMPLES; i++) {
        robot.wait(SAMPLE_INTERVAL);

        printf("[Time: %.2f s] ", robot.time());
        print_sensor_data(robot);
    }

    robot.stop();

    printf("\n--- MOTORS STOPPED ---\n");
}

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);
    robot.stop();

    printf("\n");
    printf("####################################\n");
    printf("#       NEURONIX ROBOTICS          #\n");
    printf("#       CALIBRATION V4             #\n");
    printf("#       LINE RESPONSE TEST         #\n");
    printf("####################################\n");

    printf("\nINITIAL READINGS\n");
    print_sensor_data(robot);

    test_line_response(robot);

    printf("\nFINAL READINGS\n");
    print_sensor_data(robot);

    robot.stop();
    robot.beep();

    printf("\nV4 CALIBRATION COMPLETE\n");
}
