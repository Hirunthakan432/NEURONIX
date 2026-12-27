#include "robot.h"

#include <cmath>
#include <cstdio>

// NEURONIX - RoboGames 2027 - RoboLabs Phase 1 integrated attempt
const int MAP = 1;
const int SEED = 1;

const double ARENA = 2400.0;
const double LINE = 200.0;
const double HALF_BOX = 60.0;
const double FRONT_OFF = 135.0;
const double SIDE_FWD = 103.0;
const double SIDE_OFF = 16.0;
const double LINE_FWD = 142.0;

const double WALL_GAP = LINE - SIDE_OFF;
const double CORNER = LINE - FRONT_OFF;
const double SPEED = 50.0;
const double SLOW = 25.0;
const double LOOP_S = 0.02;

const double LINE_KP = 13.0;
const double MAX_CORRECTION = 20.0;
const int LINE_THRESHOLD = 250;

const double TURN_POWER = 18.0;
const double TURN_TIMEOUT = 1.50;
const int TURN_LINE_THRESHOLD = 600;

const int MAX_BOXES = 10;
const int BOX_START_THRESHOLD = 1950;
const int BOX_END_THRESHOLD = 2050;

double box_x[MAX_BOXES];
double box_y[MAX_BOXES];
int box_count = 0;

double clamp_value(double value, double low, double high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

int clamp_motor(double value) {
    return (int)clamp_value(value, -100.0, 100.0);
}

double get_line_position(Robot& robot, bool& detected) {
    double weighted_sum = 0.0;
    double total_weight = 0.0;

    for (int i = 0; i < 5; i++) {
        double reading = robot.read_line(i);
        double weight = reading - LINE_THRESHOLD;
        if (weight < 0) weight = 0;
        weighted_sum += i * weight;
        total_weight += weight;
    }

    if (total_weight < 100.0) {
        detected = false;
        return 2.0;
    }

    detected = true;
    return weighted_sum / total_weight;
}

bool box_active = false;
double box_start_x = 0.0;
double box_y_min = 10000.0;

void save_box(double end_x) {
    if (!box_active) return;

    if (box_count < MAX_BOXES) {
        double centre_x = (box_start_x + end_x) / 2.0;
        box_x[box_count] = centre_x;
        box_y[box_count] = box_y_min;

        printf("BOX %d: X=%.1f Y=%.1f\n",
               box_count + 1, box_x[box_count], box_y[box_count]);
        box_count++;
    }

    box_active = false;
    box_y_min = 10000.0;
}

void detect_box(Robot& robot, double robot_x, double robot_y) {
    int left_distance = robot.read_left();
    double sensor_x = robot_x + SIDE_FWD;
    double estimated_box_y =
        robot_y + SIDE_OFF + left_distance + HALF_BOX;

    if (!box_active) {
        if (left_distance < BOX_START_THRESHOLD) {
            box_active = true;
            box_start_x = sensor_x;
            box_y_min = estimated_box_y;
            printf("Box detected near X=%.1f\n", sensor_x);
        }
    } else {
        if (estimated_box_y < box_y_min) {
            box_y_min = estimated_box_y;
        }

        if (left_distance > BOX_END_THRESHOLD) {
            save_box(sensor_x);
        }
    }
}

void follow_line(Robot& robot, double base_speed) {
    bool line_detected = false;
    double position = get_line_position(robot, line_detected);
    double correction = 0.0;

    if (line_detected) {
        double error = position - 2.0;
        correction = LINE_KP * error;
        correction = clamp_value(correction, -MAX_CORRECTION, MAX_CORRECTION);
    } else {
        int right_distance = robot.read_right();
        double wall_error = right_distance - WALL_GAP;
        correction = 0.10 * wall_error;
        correction = clamp_value(correction, -15.0, 15.0);
    }

    robot.set_motors(
        clamp_motor(base_speed + correction),
        clamp_motor(base_speed - correction)
    );
}

void drive_side(Robot& robot, double stop_at, bool find_boxes) {
    while (true) {
        int front_distance = robot.read_front();

        if (front_distance <= stop_at) {
            robot.stop();

            if (find_boxes && box_active) {
                double robot_x = ARENA - front_distance - FRONT_OFF;
                save_box(robot_x + SIDE_FWD);
            }

            printf("Corner reached. Front=%d\n", front_distance);
            return;
        }

        double base_speed = SPEED;
        if (front_distance < stop_at + 180.0) {
            base_speed = SLOW;
        }

        if (find_boxes) {
            double robot_x = ARENA - front_distance - FRONT_OFF;
            double robot_y = robot.read_right() + SIDE_OFF;
            detect_box(robot, robot_x, robot_y);
        }

        follow_line(robot, base_speed);
        robot.wait(LOOP_S);
    }
}

void turn_left(Robot& robot) {
    printf("Starting left turn...\n");
    robot.stop();
    robot.wait(0.10);

    bool line_lost = false;
    int line_reacquired_count = 0;
    double elapsed = 0.0;

    while (elapsed < TURN_TIMEOUT) {
        int centre_reading = robot.read_line(2);

        if (elapsed > 0.10 && centre_reading < 350) {
            line_lost = true;
        }

        if (line_lost && centre_reading >= TURN_LINE_THRESHOLD) {
            line_reacquired_count++;
            if (line_reacquired_count >= 3) break;
        } else {
            line_reacquired_count = 0;
        }

        robot.set_motors(-TURN_POWER, TURN_POWER);
        robot.wait(LOOP_S);
        elapsed += LOOP_S;
    }

    robot.stop();
    robot.wait(0.10);

    printf("Turn finished after %.2f seconds. Line reacquired: %s\n",
           elapsed,
           line_reacquired_count >= 3 ? "YES" : "NO");
}

void best_fit(double& m, double& c) {
    m = 0.0;
    c = ARENA / 2.0;

    if (box_count == 0) {
        printf("ERROR: No boxes detected.\n");
        return;
    }

    if (box_count == 1) {
        printf("WARNING: Only one box detected.\n");
        c = box_y[0];
        return;
    }

    double sum_x = 0.0;
    double sum_y = 0.0;
    double sum_xy = 0.0;
    double sum_x2 = 0.0;

    for (int i = 0; i < box_count; i++) {
        sum_x += box_x[i];
        sum_y += box_y[i];
        sum_xy += box_x[i] * box_y[i];
        sum_x2 += box_x[i] * box_x[i];
    }

    double n = (double)box_count;
    double denominator = n * sum_x2 - sum_x * sum_x;

    if (std::fabs(denominator) < 0.000001) {
        printf("ERROR: Regression denominator is zero.\n");
        return;
    }

    m = (n * sum_xy - sum_x * sum_y) / denominator;
    c = (sum_y - m * sum_x) / n;
}

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);

    box_count = 0;
    box_active = false;
    box_y_min = 10000.0;

    printf("\n====================================\n");
    printf("       NEURONIX ROBOTICS\n");
    printf("       ROBOGAMES 2027\n");
    printf("====================================\n");

    printf("SIDE 1: Bottom side\n");
    drive_side(robot, CORNER, true);
    turn_left(robot);

    for (int corner = 2; corner <= 4; corner++) {
        printf("SIDE %d\n", corner);
        drive_side(robot, CORNER, false);
        turn_left(robot);
    }

    printf("FINAL RETURN\n");
    drive_side(robot, ARENA - 300.0 - FRONT_OFF, false);
    robot.stop();

    double m = 0.0;
    double c = ARENA / 2.0;
    best_fit(m, c);

    printf("\n====================================\n");
    printf("       NEURONIX RESULTS\n");
    printf("====================================\n");
    printf("Boxes detected: %d\n", box_count);

    for (int i = 0; i < box_count; i++) {
        printf("Box %d: X=%.2f Y=%.2f\n",
               i + 1, box_x[i], box_y[i]);
    }

    printf("\nBest-fit line:\n");
    printf("y = %.6f*x + %.3f\n", m, c);

    robot.report_line(m, c);
    robot.stop();
    robot.beep();
    printf("\nNEURONIX experiment completed.\n");
}
