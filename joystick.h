#pragma once
#include <Arduino.h>
#include <ESP32-TWAI-CAN.hpp>

#define CAN_TX_PIN  0
#define CAN_RX_PIN  1   
#define CAN_MSG_ID  0x100

typedef struct {
    uint16_t A_RXR;
    uint16_t A_RYR;
    uint16_t A_RXL;
    uint16_t A_RYL;
} joystick_t;

extern joystick_t joy_val;
extern TaskHandle_t joy_handle;
extern SemaphoreHandle_t joy_mutex;

void joystick_init(void);
void joystick_task(void *pvParams);