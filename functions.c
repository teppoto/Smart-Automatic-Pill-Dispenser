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

void calibrate() {
    int revolusions = 0;
    int average_steps = 0;
    bool is_in_fall = true;

    // Turn to the falling edge
    while (gpio_get(OPT_FORK) != 0) {
        turn_one_step(1);
    }

    while (revolusions < 2) {
        turn_one_step(1);
        average_steps++;

        if (gpio_get(OPT_FORK) == 0 && !is_in_fall) {
            revolusions++;
            is_in_fall = true;
        }
        else if (gpio_get(OPT_FORK) != 0) is_in_fall = false;
    }
    average_steps = average_steps / revolusions;
}

bool pressed(const uint pin) {
    int press = 0;
    int release = 0;
    while(press < 3 && release < 3) {
        if(!gpio_get(pin)) {
            press++;
            release = 0;
        }
        else {
            release++;
            press = 0;
        }
        sleep_ms(5);
    }
    if(press > release) {
        while (!gpio_get(pin));
        return true;
    }
    else return false;
}

void leds_on(bool state) {
    for (int i = 20; i<=22; i++) {
        if (state == true) gpio_put(i, true);
        else gpio_put(i, false);
    }
    sleep_ms(200);
}

void blink_5(void) {
    for (int i = 0; i < 5; i++) {
        gpio_put(20, true);
        sleep_ms(250);
        gpio_put(20, false);
        sleep_ms(250);
    }
    printf("Pill not dropped\n");
}

void irq_handler(uint gpio, uint32_t event) {
    pill_dropped = true;
}

void run_eight() {
    int steps = REDUCTION_GEARING * EIGHT_OF_REVOLUTION;

    for (int i = 0; i < steps; i++) {
        turn_one_step(1);
    }
}

void init(void) {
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
    gpio_init(27);
    gpio_set_dir(27, GPIO_IN);
    gpio_pull_up(27);

    gpio_init(SW1);
    gpio_pull_up(SW1);

    gpio_init(20);
    gpio_init(21);
    gpio_init(22);
    gpio_set_dir(20, GPIO_OUT);
    gpio_set_dir(21, GPIO_OUT);
    gpio_set_dir(22, GPIO_OUT);
    gpio_set_irq_enabled_with_callback(27, GPIO_IRQ_EDGE_FALL, true, &irq_handler);

    gpio_set_function(RX_PIN, GPIO_FUNC_UART);
    gpio_set_function(TX_PIN, GPIO_FUNC_UART);
    uart_init(uart1, BAUDRATE);
}

void print(char *text) {
    text[strlen(text)-1] = '\0';

    printf("%s\n", text);

    // Save to eebrom


    // Print to loran

}

void lora_log(uint16_t lora_key) {
    const char* mode = "AT+MODE=LWOTAA\r\n";
    const char* key = "AT+KEY=APPKEY, ""\r\n"; //laita oma appkey
    const char* class = "AT+CLASS=A\r\n";
    const char* port = "AT+PORT=8\r\n";
    const char* join = "AT+JOIN\r\n";
    const char* msg = "AT+MSG= "" \r\n";

}

