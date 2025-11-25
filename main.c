#include "header.h"
volatile bool pill_dropped = false;
void main() {
    // Initialize chosen serial port
    init();

    int state = 1;

    while (true) {
        switch (state) {
            case 1:
                leds_on(true);
                leds_on(false);

                if (pressed(SW1)) {
                    while (pressed(SW1));
                    leds_on(true);
                    printf("state 2");
                    calibrate();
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
                int pills = 0;
                // Turn every 30sec
                //kääntyy
                printf("case 3 blink 5");
                if (!pill_dropped) blink_5();
                else pills++;
                state = 1;
                break;
        }
    }
}