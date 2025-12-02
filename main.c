#include "header.h"
volatile bool pill_dropped = false;

int main()
{
    // Initialize chosen serial port
    init();
    lora_login();

    int state = 1;
    float next_dispens = 0;
    int turns = 0;
    int pills = 0;

    while (true)
    {
        switch (state)
        {
        case 1:
            printf("State 1: Waiting\n");
            leds_on(true);
            leds_on(false);
            if (pressed(SW1))
            {
                calibrate();
                leds_on(true);
                state = 2;
            }
            break;
        case 2:
            printf("State 2: Waiting to dispense\n");
            if (pressed(SW1))
            {
                turns = 0;
                pills = 0;
                leds_on(false);
                state = 3;
                run_eight();
                next_dispens = (float)time_us_64() / TO_SEC + DISPENS_TIME;
            }
            break;
        case 3:
            // Turn every 30sec
            if (next_dispens < (float)time_us_64() / TO_SEC)
            {
                printf("\nState 3: Dispensing cycle\n");
                run_eight();
                turns++;
                next_dispens = (float)time_us_64() / TO_SEC + DISPENS_TIME;
                sleep_ms(150);
                if (!pill_dropped)
                {
                    blink_5();
                }
                else
                {
                    printf("State 3: Pill dropped\n");
                    pills++;
                }
                pill_dropped = false;
                printf("Total pills dropped: %d\n", pills);
            }
            if (turns == 7)
            {
                printf("State 3: Max turns reached, returning to state 1\n");
                state = 1;
                if (pills < 7)
                {
                    printf("Missing pills! Dropped %d out of 7 pills\n", pills);
                }
            }
            break;
        }
    }
}
