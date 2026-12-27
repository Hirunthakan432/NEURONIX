#include "robot.h"

#include <cstdio>

// ============================================================
// NEURONIX - RoboGames 2027
// Experiment 01: Turn Calibration v1
//
// This is a calibration-only program. It is not the full
// competition controller and does not submit a line answer.
// ============================================================

const int MAP = 1;
const int SEED = 1;

const double TURN_POWER = 25.0;
const double SAMPLE_INTERVAL = 0.10;
const int TOTAL_SAMPLES = 20;

// Print the five line sensors, ordered left to right.
void print_line_sensors(Robot& robot) {
    for (int i = 0; i < 5; i++) {
        printf("%4d ", robot.read_line(i));
    }
}

// Print the three distance sensors.
void print_distance_sensors(Robot& robot) {
    printf(
        "Front: %4d | Left: %4d | Right: %4d",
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

void initial_calibration(Robot& robot) {
    printf("\n========================================\n");
    printf(" INITIAL SENSOR CALIBRATION\n");
    printf("========================================\n");
    print_sensor_data(robot);
}

void test_left_rotation(Robot& robot) {
    printf("\n========================================\n");
    printf(" STARTING LEFT ROTATION\n");
    printf("========================================\n");

    // Open-loop test only: this is not guaranteed to be 90 degrees.
    robot.set_motors(-TURN_POWER, TURN_POWER);

    for (int step = 0; step < TOTAL_SAMPLES; step++) {
        robot.wait(SAMPLE_INTERVAL);

        printf("[Time: %.2f s] ", robot.time());
        print_sensor_data(robot);
    }

    robot.stop();
    printf("\nLEFT ROTATION TEST FINISHED\n");
}

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);
    robot.stop();

    printf("\n");
    printf("########################################\n");
    printf("#       NEURONIX ROBOTICS TEAM         #\n");
    printf("#          TURN CALIBRATION v1         #\n");
    printf("########################################\n");

    initial_calibration(robot);
    test_left_rotation(robot);

    printf("\nFINAL SENSOR READINGS\n");
    print_sensor_data(robot);

    robot.stop();

    printf("\n");
    printf("########################################\n");
    printf("#       CALIBRATION COMPLETE           #\n");
    printf("########################################\n");

    robot.beep();
}
