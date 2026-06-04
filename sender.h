#pragma once

extern const uint8_t receiverMAC[];

extern TaskHandle_t sender_handle;

void sender_init(void);
void sender_task(void *pvParams);
