#include "robot.h"
#include <cstdio>

const int MAP = 1;
const int SEED = 1;
const double TURN_POWER = 25.0;
const double SAMPLE_INTERVAL = 0.10;
const int TOTAL_SAMPLES = 20;

void print_line_sensors(Robot& robot) {
    for (int i = 0; i < 5; i++) {
        printf("%4d ", robot.read_line(i));
    }
}

void print_distance_sensors(Robot& robot) {
    printf("Front: %4d | Left: %4d | Right: %4d",
        robot.read_front(),
        robot.read_left(),
        robot.read_right()
    );
}

void print_sensor_data(Robot& robot) {
    printf("Line: ");
    print_line_sensors(robot);
    printf("| ");
    print_distance_sensors(robot);
    printf("\n");
}

void test_right_rotation(Robot& robot) {
    printf("\n========================================\n");
    printf(" STARTING RIGHT ROTATION\n");
    printf("========================================\n");

    robot.set_motors(TURN_POWER, -TURN_POWER);

    for (int step = 0; step < TOTAL_SAMPLES; step++) {
        robot.wait(SAMPLE_INTERVAL);
        printf("[Time: %.2f s] ", robot.time());
        print_sensor_data(robot);
    }

    robot.stop();
    printf("\nRIGHT ROTATION TEST FINISHED\n");
}

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);
    robot.stop();

    printf("\n");
    printf("########################################\n");
    printf("#       NEURONIX ROBOTICS TEAM         #\n");
    printf("#          TURN CALIBRATION v2         #\n");
    printf("#             RIGHT TURN               #\n");
    printf("########################################\n");

    printf("\nINITIAL SENSOR READINGS\n");
    print_sensor_data(robot);

    test_right_rotation(robot);

    printf("\nFINAL SENSOR READINGS\n");
    print_sensor_data(robot);

    robot.stop();

    printf("\n");
    printf("########################################\n");
    printf("#       CALIBRATION COMPLETE           #\n");
    printf("########################################\n");
    robot.beep();
}
