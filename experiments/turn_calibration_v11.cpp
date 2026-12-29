#include "robot.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

const int MAP = 1;
const int SEED = 1;

const double TURN_POWER = 15.0;
const double SAMPLE_INTERVAL = 0.05;
const double TEST_DURATION = 0.50;

const int SENSOR_COUNT = 5;
const int WINDOW_SIZE = 3;

const int MIN_READING = 0;
const int MAX_READING = 1000;

const double CHANGE_THRESHOLD = 0.30;
const double ALPHA_SMALL = 0.25;
const double ALPHA_LARGE = 0.75;

struct SensorFrame {
    int values[SENSOR_COUNT];
    int total;
    int peak_value;
    int peak_index;
    double position;
    double quality_index;
};

bool read_sensor_frame(Robot& robot, SensorFrame& frame) {
    frame.total = 0;
    frame.peak_value = -1;
    frame.peak_index = -1;

    for (int i = 0; i < SENSOR_COUNT; ++i) {
        const int value = robot.read_line(i);

        if (value < MIN_READING || value > MAX_READING) {
            return false;
        }

        frame.values[i] = value;
        frame.total += value;

        if (value > frame.peak_value) {
            frame.peak_value = value;
            frame.peak_index = i;
        }
    }

    // A zero total contains no usable position information.
    if (frame.total == 0) {
        return false;
    }

    double weighted_sum = 0.0;
    for (int i = 0; i < SENSOR_COUNT; ++i) {
        weighted_sum += static_cast<double>(i) * frame.values[i];
    }

    frame.position = weighted_sum / frame.total;

    // Diagnostic heuristic only; calibrate against known simulator readings.
    const double total_strength =
        static_cast<double>(frame.total) / (SENSOR_COUNT * MAX_READING);
    const double peak_strength =
        static_cast<double>(frame.peak_value) / MAX_READING;

    frame.quality_index = 100.0 * total_strength * peak_strength;
    return true;
}

void main_program(Robot& robot) {
    robot.choose_map(MAP, SEED);
    robot.stop();

    double history[WINDOW_SIZE] = {};
    int history_count = 0;
    int history_index = 0;

    double adaptive_position = -1.0;
    int valid_samples = 0;
    int invalid_samples = 0;

    std::printf("\n");
    std::printf("########################################\n");
    std::printf("#          NEURONIX ROBOTICS           #\n");
    std::printf("#          CALIBRATION V11             #\n");
    std::printf("#       SENSOR QUALITY DIAGNOSTICS     #\n");
    std::printf("########################################\n");
    std::printf("Map: %d | Seed: %d\n", MAP, SEED);
    std::printf("Motor command: (-15, +15) | Duration: %.2f s\n\n",
                TEST_DURATION);

    robot.set_motors(-TURN_POWER, TURN_POWER);

    while (robot.time() < TEST_DURATION) {
        robot.wait(SAMPLE_INTERVAL);

        SensorFrame frame{};
        if (!read_sensor_frame(robot, frame)) {
            ++invalid_samples;
            std::printf("[Time: %.2f s] INVALID SENSOR FRAME "
                        "(out-of-range reading or zero total)\n",
                        robot.time());
            continue;
        }

        ++valid_samples;

        history[history_index] = frame.position;
        history_index = (history_index + 1) % WINDOW_SIZE;
        if (history_count < WINDOW_SIZE) {
            ++history_count;
        }

        double moving_average = 0.0;
        for (int i = 0; i < history_count; ++i) {
            moving_average += history[i];
        }
        moving_average /= history_count;

        double alpha = ALPHA_SMALL;
        if (adaptive_position < 0.0) {
            adaptive_position = frame.position;
        } else {
            const double change =
                std::fabs(frame.position - adaptive_position);

            if (change >= CHANGE_THRESHOLD) {
                alpha = ALPHA_LARGE;
            }

            adaptive_position =
                alpha * frame.position +
                (1.0 - alpha) * adaptive_position;
        }

        std::printf(
            "[Time: %.2f s] "
            "Sensors: %d %d %d %d %d | "
            "Peak: S%d=%d | Sum: %d | "
            "Raw: %.3f | Mean: %.3f | Adaptive: %.3f | "
            "Quality*: %.1f%% | Alpha: %.2f\n",
            robot.time(),
            frame.values[0], frame.values[1], frame.values[2],
            frame.values[3], frame.values[4],
            frame.peak_index, frame.peak_value, frame.total,
            frame.position, moving_average, adaptive_position,
            frame.quality_index, alpha
        );
    }

    robot.stop();
    robot.beep();

    std::printf("\nV11 SENSOR DIAGNOSTICS COMPLETE\n");
    std::printf("Valid frames: %d | Invalid frames: %d\n",
                valid_samples, invalid_samples);
    std::printf("*Quality is an uncalibrated diagnostic index, not "
                "a probability or validated confidence score.\n");
}
