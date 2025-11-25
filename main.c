#include "header.h"


void main() {
    // Initialize chosen serial port
    stdio_init_all();

    gpio_init(OPT_FORK);
    gpio_set_dir(OPT_FORK, GPIO_IN);
    gpio_pull_up(OPT_FORK);

    gpio_init(IN1);
    gpio_init(IN2);
    gpio_init(IN3);
    gpio_init(IN4);
    gpio_set_dir(IN1, GPIO_OUT);
    gpio_set_dir(IN2, GPIO_OUT);
    gpio_set_dir(IN3, GPIO_OUT);
    gpio_set_dir(IN4, GPIO_OUT);

    gpio_init(SW1);
    gpio_pull_up(SW1);

    gpio_init(20);
    gpio_init(21);
    gpio_init(22);
    gpio_set_dir(20, GPIO_OUT);
    gpio_set_dir(21, GPIO_OUT);
    gpio_set_dir(22, GPIO_OUT);

    int state = 1;

    while (true) {
        switch (state) {
            case 1:
                leds_on(true);
                leds_on(false);
                if (pressed(SW1)) {
                    while (pressed(SW1));
                    calibrate();
                    leds_on(true);
                    state = 2;
                }
                break;
            case 2:
                if (pressed(SW1)) {
                    while (pressed(SW1));
                    leds_on(false);
                    state = 3;
                }
                break;
            case 3:
                // Turn every 30sec
                break;
        }
    }
}