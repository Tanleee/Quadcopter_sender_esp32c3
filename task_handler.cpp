#include "main.h"

void joystick_task(void *pvParams) {
    CanFrame rxFrame;
    while (1) {
        if (ESP32Can.readFrame(rxFrame, portMAX_DELAY)) {
            if (rxFrame.identifier == CAN_MSG_ID) {
                joystick_t tmp;
                tmp.A_RXL = rxFrame.data[0] | ((uint16_t)rxFrame.data[1] << 8);
                tmp.A_RYL = rxFrame.data[2] | ((uint16_t)rxFrame.data[3] << 8);
                tmp.A_RXR = rxFrame.data[4] | ((uint16_t)rxFrame.data[5] << 8);
                tmp.A_RYR = rxFrame.data[6] | ((uint16_t)rxFrame.data[7] << 8);

                xSemaphoreTake(joy_mutex, portMAX_DELAY);
                joy_val = tmp;
                xSemaphoreGive(joy_mutex);
            }
        }
    }
}

void sender_task(void *pvParams) {
    TickType_t previousWakeTime = xTaskGetTickCount();
    while (1) {
        joystick_t snapshot;
        xSemaphoreTake(joy_mutex, portMAX_DELAY);
        snapshot = joy_val;
        xSemaphoreGive(joy_mutex);

        esp_err_t result = esp_now_send(receiverMAC,
                                        (uint8_t *)&snapshot,
                                        sizeof(snapshot));
        vTaskDelayUntil(&previousWakeTime, pdMS_TO_TICKS(20));
    }
}

static uint16_t prev_j1x = 0xFFFF, prev_j1y = 0xFFFF;
static uint16_t prev_j2x = 0xFFFF, prev_j2y = 0xFFFF;

static void updateValue(int x, int y, uint16_t val, uint16_t color) {
    tft.fillRect(x, y, 60, 12, ST77XX_BLACK);
    tft.setTextColor(color);
    tft.setTextSize(1);
    tft.setCursor(x, y);
    tft.print(val);
}

static void drawCrosshair(int boxX, int boxY, int boxW, int boxH,
                           uint16_t px, uint16_t py,
                           uint16_t old_px, uint16_t old_py,
                           uint16_t color) {
    int ox = boxX + map(old_px, 0, 4095, 3, boxW - 3);
    int oy = boxY + map(old_py, 0, 4095, 3, boxH - 3);
    tft.fillCircle(ox, oy, 5, ST77XX_BLACK);
    tft.drawFastHLine(boxX, boxY + boxH / 2, boxW, color);
    tft.drawFastVLine(boxX + boxW / 2, boxY, boxH, color);
    int nx = boxX + map(px, 0, 4095, 3, boxW - 3);
    int ny = boxY + map(py, 0, 4095, 3, boxH - 3);
    tft.fillCircle(nx, ny, 5, color);
}

void display_task(void *pvParams) {
    TickType_t previousWakeTime = xTaskGetTickCount();
    while (1) {
        joystick_t tmp;
        xSemaphoreTake(joy_mutex, portMAX_DELAY);
        tmp = joy_val;
        xSemaphoreGive(joy_mutex);

        if (tmp.A_RXL != prev_j1x) updateValue(22, 58, tmp.A_RXL, ST77XX_GREEN);
        if (tmp.A_RYL != prev_j1y) updateValue(22, 72, tmp.A_RYL, ST77XX_GREEN);
        if (tmp.A_RXR != prev_j2x) updateValue(182, 58, tmp.A_RXR, ST77XX_GREEN);
        if (tmp.A_RYR != prev_j2y) updateValue(182, 72, tmp.A_RYR, ST77XX_GREEN);

        if (tmp.A_RXL != prev_j1x || tmp.A_RYL != prev_j1y)
            drawCrosshair(10, 85, 120, 120,
                          tmp.A_RXL, tmp.A_RYL,
                          prev_j1x, prev_j1y, ST77XX_YELLOW);

        if (tmp.A_RXR != prev_j2x || tmp.A_RYR != prev_j2y)
            drawCrosshair(170, 85, 120, 120,
                          tmp.A_RXR, tmp.A_RYR,
                          prev_j2x, prev_j2y, ST77XX_CYAN);

        prev_j1x = tmp.A_RXL; prev_j1y = tmp.A_RYL;
        prev_j2x = tmp.A_RXR; prev_j2y = tmp.A_RYR;

        vTaskDelayUntil(&previousWakeTime, pdMS_TO_TICKS(50));
    }
}