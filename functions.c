#include "header.h"

static const int step[8][COIL_COUNT] = {
    {1, 0, 0, 0},
    {1, 1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 1, 0},
    {0, 0, 1, 1},
    {0, 0, 0, 1},
    {1, 0, 0, 1}
};

void turn_one_step(int dir) {
    static int phase = 0;
    if (dir == 1) {
        if (phase == 7) phase = 0;
        else phase++;
    }
    else {
        if (phase == 0) phase = 7;
        else phase--;
    }

    gpio_put(IN1, step[phase][0]);
    gpio_put(IN2, step[phase][1]);
    gpio_put(IN3, step[phase][2]);
    gpio_put(IN4, step[phase][3]);
    sleep_ms(MOTOR_SPEED);
}

int calibrate() {
    int revolusions = 0;
    int average_steps = 0;
    bool is_in_fall = true;

    // Turn to the falling edge
    while (gpio_get(OPT_FORK) != 0) {
        turn_one_step(1);
    }

    while (revolusions < 3) {
        turn_one_step(1);
        average_steps++;

        if (gpio_get(OPT_FORK) == 0 && !is_in_fall) {
            revolusions++;
            is_in_fall = true;
        }
        else if (gpio_get(OPT_FORK) != 0) is_in_fall = false;
    }
    average_steps = average_steps / revolusions;
    return average_steps;
}