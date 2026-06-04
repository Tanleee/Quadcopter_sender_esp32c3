#pragma once
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include "WiFi.h"
#include "esp_now.h"
#include "joystick.h"
#include "sender.h"

#define TFT_CS    4
#define TFT_DC    3
#define TFT_RST   8
#define TFT_MOSI  7
#define TFT_CLK   6

extern Adafruit_ST7789 tft;
extern TaskHandle_t sender_handle, display_handle;

void display_task(void *pvParams);