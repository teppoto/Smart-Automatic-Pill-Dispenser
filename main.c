#include "header.h"
volatile bool pill_dropped = false;
void main() {
    // Initialize chosen serial port
    init();

    int state = 1;
    float next_dispens = 0;
    int turns = 0;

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
                    run_eight();
                    next_dispens = (float)time_us_64()/TO_SEC + DISPENS_TIME;

                }
                break;
            case 3:
                int pills = 0;
                // Turn every 30sec
                if (next_dispens < (float)time_us_64()/TO_SEC) {
                    run_eight();
                    turns++;
                    next_dispens = (float)time_us_64()/TO_SEC + DISPENS_TIME;
                    if (!pill_dropped) blink_5();
                    else pills++;
                }
                if (turns == 7) {
                    state = 1;
                }
                break;
        }
    }
}