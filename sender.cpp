#include "main.h"

const uint8_t receiverMAC[] = {0x18, 0x8b, 0x0e, 0x91, 0xa3, 0x30};

void sender_OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
    Serial.print("\r\nLast Packet Send Status:\t");
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void sender_init()
{
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK)
    {
        Serial.println("ESP Now init fail !");
        return;
    }

    esp_now_register_send_cb(esp_now_send_cb_t(sender_OnDataSent));

    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, receiverMAC, 6);
    peerInfo.channel = 0;
    peerInfo.ifidx = WIFI_IF_STA;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) != ESP_OK)
    {
        Serial.println("Add peer failed !");
        return;
    }

    Serial.println("Add peer successfully.");
}