#include <sys/unistd.h>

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

void recalibrate() {
    uint8_t turns = read_turns();

    if (gpio_get(OPT_FORK) != 0) {
        while (gpio_get(OPT_FORK) != 0) { // centering to the hole
            turn_one_step(-1);
        }
    }
    else {
        while (gpio_get(OPT_FORK) == 0 && turns < 6) { // centering to the hole
            turn_one_step(1);
        }
    }


    // alignment
    //turn_one_step(115);

    for (int i = 0; i<CENTER_TO_HOLE; i++) {
        turn_one_step(-1);
    }

    // turning back to the position where the device was turning before the power was cut off
    for (int i = 0; i < turns; i++) run_eight();
}

void calibrate() {
    int revolusions = 0;
    int average_steps = 0;
    bool is_in_fall = true;

    // Turn to the falling edge
    while (gpio_get(OPT_FORK) != 0) {
        turn_one_step(1);
    }

    while (revolusions < 1) {
        turn_one_step(1);
        average_steps++;

        if (gpio_get(OPT_FORK) == 0 && !is_in_fall) {
            revolusions++;
            is_in_fall = true;
        }
        else if (gpio_get(OPT_FORK) != 0) is_in_fall = false;
    }

    // Center to the hole
    for (int i = 0; i<CENTER_TO_HOLE; i++) {
        turn_one_step(1);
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

    //opto
    gpio_init(OPT_FORK);
    gpio_set_dir(OPT_FORK, GPIO_IN);
    gpio_pull_up(OPT_FORK);

    //stepper
    gpio_init(IN1);
    gpio_init(IN2);
    gpio_init(IN3);
    gpio_init(IN4);
    gpio_set_dir(IN1, GPIO_OUT);
    gpio_set_dir(IN2, GPIO_OUT);
    gpio_set_dir(IN3, GPIO_OUT);
    gpio_set_dir(IN4, GPIO_OUT);

    //piezo
    gpio_init(27);
    gpio_set_dir(27, GPIO_IN);
    gpio_pull_up(27);
    gpio_set_irq_enabled_with_callback(27, GPIO_IRQ_EDGE_FALL, true, &irq_handler);

    gpio_init(SW1);
    gpio_pull_up(SW1);

    //leds
    gpio_init(20);
    gpio_init(21);
    gpio_init(22);
    gpio_set_dir(20, GPIO_OUT);
    gpio_set_dir(21, GPIO_OUT);
    gpio_set_dir(22, GPIO_OUT);


    //i2c
    i2c_init(i2c0, 100*1000);
    gpio_set_function(16, GPIO_FUNC_I2C);
    gpio_set_function(17, GPIO_FUNC_I2C);
    gpio_pull_up(16);
    gpio_pull_up(17);


    gpio_set_function(RX_PIN, GPIO_FUNC_UART);
    gpio_set_function(TX_PIN, GPIO_FUNC_UART);
    uart_init(uart1, BAUDRATE);
}

void lora_login() {
    char rx_str[STR_LEN];
    bool attempt;
    bool connected = false;
    enum LOGIN state = MODE;

while (!connected) {

    if (!is_connection_uart())
    {
        printf("No connection to UART\n");
        continue;
    }
        switch (state)
        {
        case MODE:
            attempt = uart_write(MODE_LWOTAA, strlen(MODE_LWOTAA), rx_str, DEF_WAIT_TIME);
            if (attempt && strstr(rx_str, MODE_RESPONSE))
            {
                state = KEY;
                printf("Mode set, going to appkey\n");
            }
            else
            {
                printf("Failed to set mode\n");
                state = MODE;
            }
            break;
        case KEY:
            attempt = uart_write(APPKEY, strlen(APPKEY), rx_str, DEF_WAIT_TIME);
            if (attempt && strstr(rx_str, KEY_RESPONSE))
            {
                printf("Key set, going to class\n");
                state = CLASS;
            }
            else
            {
                printf("Failed to set key\n");
                state = KEY;
            }
            break;
        case CLASS:
            attempt = uart_write(CLASS_A, strlen(CLASS_A), rx_str, DEF_WAIT_TIME);
            if (attempt && strstr(rx_str, CLASS_RESPONSE))
            {
                printf("Class set, going to port\n");
                state = PORT;
            }
            else
            {
                printf("Failed to set class\n");
                state = CLASS;
            }
            break;
        case PORT:
            attempt = uart_write(PORT_8, strlen(PORT_8), rx_str, DEF_WAIT_TIME);
            if (attempt && strstr(rx_str, PORT_RESPONSE))
            {
                printf("Port set, going to join\n");
                state = JOIN;
            }
            else
            {
                printf("Failed to set port\n");
                state = PORT;
            }
            break;
        case JOIN:
            attempt = uart_write(JOIN_START, strlen(JOIN_START), rx_str, JOIN_WAIT_TIME);
            if (attempt && strstr(rx_str, JOIN_RESPONSE) && !strstr(rx_str, "+JOIN: Join failed"))
            {
                printf("Lora login successful\n");
                connected = true;
            }
            else
            {
                printf("Join failed, trying again\n");
                state = JOIN;
            }
            break;
        }
    }
}

void send_lora(enum LORA state)
{
    char rx_str[STR_LEN];

    switch (state)
    {
    case BOOT:
        uart_write(BOOT_MSG, strlen(BOOT_MSG), rx_str, MSG_WAIT_TIME);
        break;
    case CALIB:
        uart_write(CALIB_MSG, strlen(CALIB_MSG), rx_str, MSG_WAIT_TIME);
        break;
    case READY:
        uart_write(READY_MSG, strlen(READY_MSG), rx_str, MSG_WAIT_TIME);
        break;
    case PILL_DROPPED:
        uart_write(DROPPED_MSG, strlen(DROPPED_MSG), rx_str, MSG_WAIT_TIME);
        break;
    case NOT_DROPPED:
        uart_write(NOT_DROPPED_MSG, strlen(NOT_DROPPED_MSG), rx_str, MSG_WAIT_TIME);
        break;
    case EMPTY:
        uart_write(EMPTY_MSG, strlen(EMPTY_MSG), rx_str, MSG_WAIT_TIME);
        break;
    case OFF_DURING_TURNING:
        uart_write(OFF_DURING_TURNING_MSG, strlen(OFF_DURING_TURNING_MSG), rx_str, MSG_WAIT_TIME);
        break;
    }
}

bool is_connection_uart() {
    int count = 0;
    char rx_str[STR_LEN];
    const char connect_com[] = "AT\r\n";

    while (count < 5) {
        uart_write_blocking(uart1, connect_com, strlen(connect_com));
        if (uart_read(rx_str, STR_LEN, DEF_WAIT_TIME)) {
            if (strcmp(rx_str, " +AT: OK")) {
                //printf("Connected to LoRa module\n");
                return true;
            }
            printf("Incorrect response\n");
        }
        count++;
    }
    printf("Module not responding\n");
    return false;
}

bool uart_read(char *rx_str, int size, uint wait_time) {
    int pos = 0;
    bool got_value = false;

    while (uart_is_readable_within_us(uart1, wait_time)) {
        char c = uart_getc(uart1);
        if (c == '\r' || c == '\n') {
            rx_str[pos] = '\0';
            got_value = true;
        } else {
            if (pos < size - 1) {
                rx_str[pos++] = c;
            }
        }
    }

    if (got_value) return true;
    else return false;
}
void save_status(uint16_t mem_address, uint8_t *data, size_t bytes) {
    uint8_t status[bytes+2];
    status[0] = mem_address >> 8;
    status[1] = mem_address & 0xFF;

    memcpy(status+2, data, bytes);

    i2c_write_blocking(I2C_PORT, DEFAULT_ADDRESS, status, bytes+2, false);
    sleep_ms(MAX_CYCLE);
}
void read_status(uint16_t mem_address, uint8_t *data, size_t bytes) {
    int addr_len = 2;
    uint8_t status[bytes+2];
    status[0] = mem_address >> 8;
    status[1] = mem_address & 0xFF;

    i2c_write_blocking(I2C_PORT, DEFAULT_ADDRESS, status, addr_len, true);
    i2c_read_blocking(I2C_PORT, DEFAULT_ADDRESS, data, bytes, false);
}

uint8_t read_switch(void) {
    uint8_t state = 0x00;
    read_status(SWITCH_STATE_ADDR, &state, 1);
    return state;
}
void save_switch(uint8_t state) {
    save_status(SWITCH_STATE_ADDR, &state, 1);
}

uint8_t read_turns(void) {
    uint8_t turns = 0;
    read_status(MOTOR_STATE_ADDR, &turns, 1);
    return turns;
}
void save_turns(uint8_t turns) {
    save_status(MOTOR_STATE_ADDR, &turns, 1);
}

uint8_t read_pills(void) {
    uint8_t pills = 0;
    read_status(PILL_AMOUNT_ADDR, &pills, 1);
    return pills;
}

void save_pills(uint8_t amount) {
    save_status(PILL_AMOUNT_ADDR, &amount, 1);
}

void save_turning(uint8_t turning) {
    save_status(TURNING_STATE_ADDR, &turning, 1);
}
uint8_t read_turn(void) {
    uint8_t turning = 0;
    read_status(TURNING_STATE_ADDR, &turning, 1);
    return turning;
}

/*void save_dispense(float next) {
    uint size = sizeof(float) + 2;
    uint8_t data[size];
    data[0] = NEXT_DISPENSE_ADDR >> 8;
    data[1] = NEXT_DISPENSE_ADDR & 0xFF;

    memcpy(data+2, &next, 4);

    i2c_write_blocking(I2C_PORT, DEFAULT_ADDRESS, data, size, false);
    sleep_ms(MAX_CYCLE);
}

void read_dispense(float *value) {
    uint size = sizeof(float);
    uint8_t data[size];
    read_status(NEXT_DISPENSE_ADDR, data, 4);
    memcpy(value, data, sizeof(float));
}*/

void save_dispence_time(int next) {
    uint size = sizeof(int) + 2;
    uint8_t data[size];
    data[0] = NEXT_DISPENSE_ADDR >> 8;
    data[1] = NEXT_DISPENSE_ADDR & 0xFF;

    memcpy(data+2, &next, sizeof(int));

    i2c_write_blocking(I2C_PORT, DEFAULT_ADDRESS, data, size, false);
    sleep_ms(MAX_CYCLE);
}

void read_dispence_time(int *value) {
    uint size = sizeof(int);
    uint8_t data[size];
    read_status(NEXT_DISPENSE_ADDR, data, size);
    memcpy(value, data, size);
}

bool uart_write(const char *com, size_t size, char *rx_str, uint wait_time) {
    uart_write_blocking(uart1, com, size);
    if (uart_read(rx_str, STR_LEN, wait_time)) {
        printf("received: %s\n", rx_str);
        return true;
    } else {
        printf("Module stopped responding\n");
        return false;
    }
}

float time_sec() {
    return (float) time_us_64() / TO_SEC;
}

bool blink_loop() {
    float time = time_sec()+(float)0.8;
    leds_on(true);

    while (time > time_sec()) {
        if (pressed(SW1)) {
            return true;
        }
    }

    time = time_sec()+(float)0.8;
    leds_on(false);

    while (time > time_sec()) {
        if (pressed(SW1)) {
            return true;
        }
    }
    return false;
}


void reset_values() {
    uint8_t state = 1;
    int turns = 0;
    save_turns(turns);
    save_switch(state);
    save_pills(0);
    send_lora(EMPTY);
    save_dispence_time(0);
}