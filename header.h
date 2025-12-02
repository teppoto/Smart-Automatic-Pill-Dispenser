#include <stdio.h>
#include "pico/stdlib.h"
#include <string.h>

// Lora defines
#define LORA_KEY e391bd0f0863fc6a19223e75215a3f83 // Your own lora key
#define DEF_WAIT_TIME 100000 // In 100000us = 100ms
#define RX_PIN 4
#define TX_PIN 5
#define BAUDRATE 9600
#define STR_LEN 255

// MOTOR
#define OPT_FORK 28
#define IN1 2
#define IN2 3
#define IN3 6
#define IN4 13

#define SW1 8


#define COIL_COUNT 4
#define MOTOR_SPEED 2

#define EIGHT_OF_REVOLUTION 8
#define REDUCTION_GEARING 64
#define TO_SEC 1000000
#define DISPENS_TIME 5 // Seconds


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


void join_network(void);
