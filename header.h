#include <stdio.h>
#include "pico/stdlib.h"
#include <string.h>

// GPIO PINS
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
#define RX_PIN 4
#define TX_PIN 5
#define BAUDRATE 9600

void turn_one_step(int dir); // Dir_right = 1 and Dir_left = -1
void calibrate();
bool pressed(const uint pin);
void leds_on(bool state);
void init(void);
void irq_handler(uint gpio, uint32_t event);
void blink_5(void);
extern volatile bool pill_dropped;
void run_eight();
void lora_log(uint16_t lora_key);



void join_network(void);
