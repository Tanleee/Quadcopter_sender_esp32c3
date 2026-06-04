#include "main.h"

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST);

TaskHandle_t joy_handle, sender_handle, display_handle;
SemaphoreHandle_t joy_mutex;

void drawStaticUI() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(2);
  tft.setCursor(60, 5);
  tft.print("CAN Joystick");
  tft.drawFastHLine(0, 28, 320, ST77XX_WHITE);

  tft.setTextColor(ST77XX_YELLOW);
  tft.setTextSize(2);
  tft.setCursor(10, 35);
  tft.print("J1");
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 58);
  tft.print("X:");
  tft.setCursor(10, 72);
  tft.print("Y:");
  tft.drawRect(10, 85, 120, 120, ST77XX_YELLOW);
  tft.drawFastHLine(10, 145, 120, ST77XX_YELLOW);
  tft.drawFastVLine(70, 85, 120, ST77XX_YELLOW);

  tft.drawFastVLine(160, 28, 180, ST77XX_WHITE);

  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(2);
  tft.setCursor(170, 35);
  tft.print("J2");
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(170, 58);
  tft.print("X:");
  tft.setCursor(170, 72);
  tft.print("Y:");
  tft.drawRect(170, 85, 120, 120, ST77XX_CYAN);
  tft.drawFastHLine(170, 145, 120, ST77XX_CYAN);
  tft.drawFastVLine(230, 85, 120, ST77XX_CYAN);

  tft.drawFastHLine(0, 215, 320, ST77XX_WHITE);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 222);
  tft.print("CAN: --  |  ID: 0x100  |  125kbps");
}

void setup() {
  Serial.begin(115200);

  // TFT
  tft.init(240, 320);
  tft.invertDisplay(false);
  tft.setRotation(1);
  drawStaticUI();

  // CAN
  joystick_init();

  // ESP-NOW
  sender_init();

  // Mutex
  joy_mutex = xSemaphoreCreateMutex();
  configASSERT(joy_mutex != NULL);

  BaseType_t status;

  status = xTaskCreate(joystick_task, "joy_task", 4096, NULL, 3, &joy_handle);
  configASSERT(status == pdPASS);

  status = xTaskCreate(sender_task, "sender_task", 2048, NULL, 2, &sender_handle);
  configASSERT(status == pdPASS);

  status = xTaskCreate(display_task, "display_task", 4096, NULL, 1, &display_handle);
  configASSERT(status == pdPASS);
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}