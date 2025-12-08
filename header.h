#include <stdio.h>
#include "pico/stdlib.h"
#include <string.h>
#include <hardware/i2c.h>
#include "pico/util/queue.h"


// Lora defines
#define DEF_WAIT_TIME 200000 // In 100000us = 100ms,
#define JOIN_WAIT_TIME 10000000 //25 seconds
#define MSG_WAIT_TIME 5000000 //5 seconds
#define RX_PIN 4
#define TX_PIN 5
#define BAUDRATE 9600
#define STR_LEN 255

#define MODE_LWOTAA "AT+MODE=LWOTAA\r\n"
#define APPKEY "AT+KEY=APPKEY,9682904667b101dfbc0863b13d732985\r\n" // set your own appkey, otsolore e391bd0f0863fc6a19223e75215a3f83
#define CLASS_A "AT+CLASS=A\r\n"
#define PORT_8 "AT+PORT=8\r\n"
#define JOIN_START "AT+JOIN\r\n"

#define MODE_RESPONSE "+MODE: LWOTAA"
#define KEY_RESPONSE "+KEY: APPKEY"
#define CLASS_RESPONSE ""
#define PORT_RESPONSE "+PORT: 8"
#define JOIN_RESPONSE "+JOIN: Done"

#define BOOT_MSG "AT+MSG=boot\n\r"
#define CALIB_MSG "AT+MSG=calib\n\r"
#define READY_MSG "AT+MSG=rdy\n\r"
#define DROPPED_MSG "AT+MSG=pd\n\r"
#define NOT_DROPPED_MSG "AT+MSG=-pd\n\r"
#define EMPTY_MSG "AT+MSG=empty\n\r"
#define OFF_DURING_TURNING_MSG "AT+MSG=-dur\n\r"

// MOTOR
#define OPT_FORK 28
#define IN1 2
#define IN2 3
#define IN3 6
#define IN4 13
#define COIL_COUNT 4
#define MOTOR_SPEED 2
#define EIGHT_OF_REVOLUTION 8
#define REDUCTION_GEARING 64
#define TO_SEC 1000000


//I2C
#define I2C_PORT i2c0
#define DEFAULT_ADDRESS 0x50
#define MAX_CYCLE 10 //ms
#define SWITCH_STATE_ADDR 0x00
#define MOTOR_STATE_ADDR 0x01
#define TURNING_STATE_ADDR 0x02
#define PILL_AMOUNT_ADDR 0x03
#define NEXT_DISPENSE_ADDR 0x04
#define SINCE_BOOT 0x09

#define DISPENS_TIME 5 // Seconds
#define CENTER_TO_HOLE 115 // alignment
#define SW1 8

// enum
enum LORA
{
    BOOT = 1,
    CALIB = 2,
    READY = 3,
    PILL_DROPPED = 4,
    NOT_DROPPED = 5,
    EMPTY = 6,
    OFF_DURING_TURNING = 7
};

enum LOGIN
{
    MODE = 1,
    KEY = 2,
    CLASS = 3,
    PORT = 4,
    JOIN = 5
};



void turn_one_step(int dir); // Dir_right = 1 and Dir_left = -1
void calibrate();
bool pressed(const uint pin);
void leds_on(bool state);
void init(void);
void irq_handler(uint gpio, uint32_t event);
void blink_5(void);
extern volatile bool pill_dropped;
void run_eight();
void lora_login();
bool is_connection_uart();
bool uart_read(char *rx_str, int size, uint wait_time);
bool uart_write(const char *com, size_t size, char *rx_str, uint wait_time);

float get_sec();

void reset_values();
void join_network(void);

void lora_log(uint16_t lora_key);

void read_status(uint16_t mem_address, uint8_t *data, size_t bytes);
void save_status(uint16_t mem_address, uint8_t *data, size_t bytes);

uint8_t read_switch(void);
void save_switch(uint8_t state);

void save_turns(uint8_t turns);
uint8_t read_turns(void);

void save_pills(uint8_t amount);
uint8_t read_pills(void);

void read_dispense(float *value);
void save_dispense(float next);

void save_turning(uint8_t turning);
uint8_t read_turn(void);

void recalibrate();

void send_lora(enum LORA state);

void read_dispence_time(int *value);
void save_dispence_time(int next);
float time_sec();
bool blink_loop();