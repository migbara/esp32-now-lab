#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <esp_now.h>
#define LED_PIN 13
#define NUM_LEDS 25
Adafruit_NeoPixel pixels(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

struct Message
{
    char text[32];
};

uint8_t receiverMac[] = {0x7C, 0x87, 0xCE, 0xB5, 0x2F, 0x5B};

volatile bool blinkLed = false;
unsigned long ledOffTime = 0;

// =====================================================
// Callback de envío
// =====================================================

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

// =====================================================
// Callback de recepción
// =====================================================

void OnDataRecv(const uint8_t *mac,
                const uint8_t *incomingData,
                int len)
{
    Message msg;

    memcpy(&msg, incomingData, sizeof(msg));

    Serial.print("Received: ");
    Serial.println(msg.text);

    if (strcmp(msg.text, "ACK") == 0)
    {
        blinkLed = true;
    }
}

// =====================================================
// Setup
// =====================================================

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
    esp_now_register_recv_cb(OnDataRecv);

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

// =====================================================
// Loop
// =====================================================

void loop()
{
    // Gestión del LED cuando llega ACK

    if (blinkLed)
    {
        blinkLed = false;

        pixels.clear();
        pixels.show();

        ledOffTime = millis() + 500;
    }

    if (ledOffTime != 0 && millis() >= ledOffTime)
    {
        
        

        for (int i = 0; i < NUM_LEDS; i++)
        {
            pixels.setPixelColor(i, pixels.Color(0, 50, 0));
        }
        pixels.show();

        ledOffTime = 0;
    }

    // Envío de HELLO

    Message msg;

    strcpy(msg.text, "HELLO");

    esp_err_t result =
        esp_now_send(receiverMac,
                     (uint8_t *)&msg,
                     sizeof(msg));

    Serial.print("Sending: ");
    Serial.println(msg.text);

    if (result != ESP_OK)
    {
        Serial.println("Send failed");
    }

    delay(5000);
}