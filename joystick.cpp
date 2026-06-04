#include "joystick.h"

joystick_t joy_val = {};

void joystick_init(void) {
    ESP32Can.setPins(CAN_TX_PIN, CAN_RX_PIN);
    ESP32Can.setRxQueueSize(10);
    ESP32Can.setTxQueueSize(5);

    if (ESP32Can.begin(ESP32Can.convertSpeed(125))) {
        Serial.println("CAN OK - 125kbps");
    } else {
        Serial.println("CAN FAILED!");
    }
}