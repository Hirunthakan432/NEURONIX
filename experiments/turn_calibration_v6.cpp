#include "robot.h"
#include <cstdio>

const int MAP = 1;
const int SEED = 1;

const double TURN_POWER = 15.0;
const double SAMPLE_INTERVAL = 0.05;
const double MAX_DURATION = 1.0;

const int TARGET_SENSOR = 4;
const int LINE_THRESHOLD = 800;
const int REQUIRED_CONFIRMATIONS = 2;

int find_strongest_sensor(Robot& robot, int& strongest_value) {
    int strongest_index = 0;
    strongest_value = -1;

    for (int i = 0; i < 5; i++) {
        int value = robot.read_line(i);

        if (value > strongest_value) {
            strongest_value = value;
            strongest_index = i;
        }
    }

    return strongest_index;
}

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);
    robot.stop();

    printf("\n");
    printf("####################################\n");
    printf("#       NEURONIX ROBOTICS          #\n");
    printf("#       CALIBRATION V6             #\n");
    printf("#       REVERSE LINE DETECTION     #\n");
    printf("####################################\n");

    int confirmations = 0;
    bool detected = false;

    printf("\nStarting reverse-direction test...\n");

    // Opposite direction from V5
    robot.set_motors(-TURN_POWER, TURN_POWER);

    while (robot.time() < MAX_DURATION) {
        robot.wait(SAMPLE_INTERVAL);

        int strongest_value = 0;
        int strongest_sensor =
            find_strongest_sensor(robot, strongest_value);

        printf(
            "[Time: %.2f s] Strongest sensor: %d (%d)\n",
            robot.time(),
            strongest_sensor,
            strongest_value
        );

        if (strongest_sensor == TARGET_SENSOR &&
            strongest_value >= LINE_THRESHOLD) {
            confirmations++;
        } else {
            confirmations = 0;
        }

        if (confirmations >= REQUIRED_CONFIRMATIONS) {
            detected = true;
            break;
        }
    }

    robot.stop();

    printf("\n--- TEST RESULT ---\n");

    if (detected) {
        printf("Reverse target response detected.\n");
    } else {
        printf("Timeout: reverse target response not confirmed.\n");
    }

    printf("Confirmation count: %d\n", confirmations);

    robot.beep();

    printf("\nV6 TEST COMPLETE\n");
}
