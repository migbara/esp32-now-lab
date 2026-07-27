#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

struct Message
{
    char text[32];
};

uint8_t receiverMac[] = {0x7C, 0x87, 0xCE, 0xB5, 0x2F, 0x5B};

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
    Serial.print("Send status: ");

    if (status == ESP_NOW_SEND_SUCCESS)
    {
        Serial.println("SUCCESS");
    }
    else
    {
        Serial.println("FAILED");
    }
}

void setup()
{
    Serial.begin(115200);

    delay(3000);

    Serial.println();
    Serial.println("=================================");
    Serial.println("ESP32 Controller");
    Serial.println("=================================");

    WiFi.mode(WIFI_STA);

    Serial.print("MAC Address: ");
    Serial.println(WiFi.macAddress());

    if (esp_now_init() != ESP_OK)
    {
        Serial.println("ERROR: ESP-NOW init failed");
        return;
    }

    esp_now_register_send_cb(OnDataSent);

    esp_now_peer_info_t peerInfo = {};

    memcpy(peerInfo.peer_addr, receiverMac, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) != ESP_OK)
    {
        Serial.println("Failed to add peer");
        return;
    }

    Serial.println("ESP-NOW initialized OK");
    Serial.println("Receiver peer added");
}

void loop()
{
    Message msg;

    strcpy(msg.text, "HELLO");

    esp_err_t result =
        esp_now_send(receiverMac, (uint8_t *)&msg, sizeof(msg));

    Serial.print("Sending: ");
    Serial.println(msg.text);

    if (result != ESP_OK)
    {
        Serial.println("Send failed");
    }

    delay(5000);
}