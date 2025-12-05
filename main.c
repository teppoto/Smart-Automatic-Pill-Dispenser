#include "header.h"
volatile bool pill_dropped = false;

int main() {
    init();
    //lora_login(); //Requires that a connection is made until it moves on from here
    send_lora(BOOT);

    float next_dispens = 0;
    uint8_t state = read_switch();
    int turns = read_turns();
    int pills = read_pills();
    int value = 0;
    int turning = read_turn();
    if (turning) recalibrate();


    while (true) {
        switch (state) {
            case 1:
                printf("State 1: Waiting\n");
                leds_on(true);
                leds_on(false);
                if (queue_is_empty(&events)) {
                    printf("Queue is empty.\n");
                }
                else {
                    printf("Queue is not empty.\n");
                }
                while (queue_try_remove(&events, &value)) {
                    gpio_set_irq_enabled(SW1, GPIO_IRQ_EDGE_FALL, false);
                    while (pressed(SW1));
                    calibrate();
                    state = 2;
                    save_switch(state);
                    send_lora(CALIB);
                    gpio_set_irq_enabled(SW1, GPIO_IRQ_EDGE_FALL, true);
                }
                break;
            case 2:
                printf("State 2: Waiting to dispense\n");
                leds_on(true);
                while (queue_try_remove(&events, &value)) {
                    gpio_set_irq_enabled(SW1, GPIO_IRQ_EDGE_FALL, false);
                    while (pressed(SW1));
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
                if (next_dispens < time_sec()) {
                    printf("\nState 3: Dispensing cycle\n");
                    save_turning(1);
                    run_eight();
                    save_turning(0);
                    turns++;
                    printf("turn %d\n", turns);
                    save_turns(turns);
                    next_dispens = time_sec() + DISPENS_TIME;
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
