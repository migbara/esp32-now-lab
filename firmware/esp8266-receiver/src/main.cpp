#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <espnow.h>


void OnDataRecv(uint8_t *mac, uint8_t *incomingData, uint8_t len);
void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus);

struct Message
{
    char text[32];
};

volatile bool blinkLed = false;
volatile bool sendAck = false;

uint8_t senderMac[6];
unsigned long ledOffTime = 0;

// =====================================================
// Callback cuando recibimos datos
// =====================================================

void OnDataRecv(uint8_t *mac, uint8_t *incomingData, uint8_t len)
{
    Message msg;

    memcpy(&msg, incomingData, sizeof(msg));

    Serial.println();
    Serial.println("Packet received");
    Serial.print("Message: ");
    Serial.println(msg.text);

    memcpy(senderMac, mac, 6);

    blinkLed = true;
    sendAck = true;

    Serial.println("ACK queued");
}

// =====================================================
// Callback cuando termina un envío
// =====================================================

void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus)
{
    Serial.print("ACK send status: ");

    if (sendStatus == 0)
    {
        Serial.println("SUCCESS");
    }
    else
    {
        Serial.println("FAILED");
    }
}

// =====================================================
// Setup
// =====================================================

void setup()
{
    Serial.begin(115200);

    delay(3000);

    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, HIGH);

    Serial.println();
    Serial.println("=================================");
    Serial.println("ESP8266 Receiver");
    Serial.println("=================================");

    WiFi.mode(WIFI_STA);

    Serial.print("MAC Address: ");
    Serial.println(WiFi.macAddress());

    if (esp_now_init() != 0)
    {
        Serial.println("ERROR initializing ESP-NOW");
        return;
    }

    esp_now_set_self_role(ESP_NOW_ROLE_COMBO);

    esp_now_register_recv_cb(OnDataRecv);
    esp_now_register_send_cb(OnDataSent);

    Serial.println("ESP-NOW initialized OK");
    Serial.println("Receiver ready");
}

// =====================================================
// Loop principal
// =====================================================

void loop()
{
    // Parpadeo LED
    if (blinkLed)
    {
        blinkLed = false;

        digitalWrite(LED_BUILTIN, LOW);
        ledOffTime = millis() + 500;
    }

    if (ledOffTime != 0 && millis() >= ledOffTime)
    {
        digitalWrite(LED_BUILTIN, HIGH);
        ledOffTime = 0;
    }

    // Envío de ACK
    if (sendAck)
    {
        sendAck = false;

        Message ack;
        strcpy(ack.text, "ACK");

        uint8_t result =
            esp_now_send(senderMac,
                         (uint8_t *)&ack,
                         sizeof(ack));

        Serial.print("ACK send result: ");
        Serial.println(result);
    }
}