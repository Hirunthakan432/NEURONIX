#include "robot.h"
#include <cstdio>

const int MAP = 1;
const int SEED = 1;

const double TURN_POWER = 15.0;
const double SAMPLE_INTERVAL = 0.05;
const int TOTAL_SAMPLES = 10;

void print_sensor_data(Robot& robot) {
    printf("Line: ");

    for (int i = 0; i < 5; i++) {
        printf("%4d ", robot.read_line(i));
    }

    printf("| Front: %4d | Left: %4d | Right: %4d\n",
        robot.read_front(),
        robot.read_left(),
        robot.read_right()
    );
}

void controlled_right_turn(Robot& robot) {
    printf("\n--- V3 RIGHT TURN TEST ---\n");

    robot.set_motors(TURN_POWER, -TURN_POWER);

    for (int i = 0; i < TOTAL_SAMPLES; i++) {
        robot.wait(SAMPLE_INTERVAL);

        printf("[Time: %.2f s] ", robot.time());
        print_sensor_data(robot);
    }

    robot.stop();

    printf("\n--- ROTATION STOPPED ---\n");
}

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);
    robot.stop();

    printf("\n");
    printf("####################################\n");
    printf("#       NEURONIX ROBOTICS          #\n");
    printf("#       CALIBRATION V3             #\n");
    printf("#       CONTROLLED RIGHT TURN      #\n");
    printf("####################################\n");

    printf("\nINITIAL SENSOR READINGS\n");
    print_sensor_data(robot);

    controlled_right_turn(robot);

    printf("\nFINAL SENSOR READINGS\n");
    print_sensor_data(robot);

    robot.stop();
    robot.beep();

    printf("\nV3 CALIBRATION COMPLETE\n");
}
