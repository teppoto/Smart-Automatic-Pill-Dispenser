#include "header.h"
volatile bool pill_dropped = false;

int main() {
    init();
    //lora_login(); //Requires that a connection is made until it moves on from here
    send_lora(BOOT);

    uint8_t state = read_switch();
    int turns = read_turns();
    int pills = read_pills();
    int turning = read_turn();
    if (turning)
    {
        send_lora(OFF_DURING_TURNING);
        recalibrate();
    }
    int boot_time = 0;
    read_dispence_time(&boot_time);
    float next_dispens = (float)boot_time+time_sec();


    //leds on
    //while loop 200ms katsoo painetaanko
    //leds off
    //while loop 200ms katsoo painetaanko

    while (true) {
        switch (state) {
            case 1:
                printf("State 1: Waiting\n");
                if (blink_loop()) {
                    leds_on(false);
                    calibrate();
                    state = 2;
                    save_switch(state);
                    send_lora(CALIB);
                }
                break;
            case 2:
                printf("State 2: Waiting to dispense\n");
                leds_on(true);
                if (pressed(SW1)) {
                    turns = read_turns();
                    printf("Preparing\n");
                    pills = read_pills();
                    leds_on(false);
                    state = 3;
                    save_switch(state);
                    send_lora(READY);

                    next_dispens = time_sec() + DISPENS_TIME;
                }
                break;
            case 3:
                // Turn every 30sec
                // Saves the time to the next dispense between 0-DISPENSE_TIME
                save_dispence_time((int)(next_dispens-time_sec()));
                //printf("Time: %.2f,  Next: %.2f\n", time_sec(), next_dispens);
                //printf("Boot time: %d\n", (int)(next_dispens-time_sec()+1));

                if (next_dispens <= time_sec()) {
                    printf("\nState 3: Dispensing cycle\n");
                    save_turning(1);
                    run_eight();
                    next_dispens = time_sec() + DISPENS_TIME;
                    save_dispence_time(DISPENS_TIME);
                    save_turning(0);
                    turns++;
                    printf("turn %d\n", turns);
                    save_turns(turns);
                    sleep_ms(150);
                    if (!pill_dropped) {
                        blink_5();
                        send_lora(NOT_DROPPED);
                    } else {
                        printf("State 3: Pill dropped\n");
                        pills++;
                        save_pills(pills);
                        send_lora(PILL_DROPPED);
                    }
                    pill_dropped = false;
                    printf("Total pills dropped: %d\n", pills);
                }
                    if (turns >= 7) {
                        printf("State 3: Max turns reached, returning to state 1\n");
                        state = 1;
                        turns = 0;
                        save_turns(turns);
                        save_switch(state);
                        save_pills(0);
                        send_lora(EMPTY);
                        save_dispence_time(0);

                        if (pills < 7) {
                            printf("Missing pills! Dropped %d out of 7 pills\n", pills);
                        }
                    }

                break;
            default:
                state = 1;
                break;
        }
    }
}