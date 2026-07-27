#include <Arduino.h>
#include <ESP8266WiFi.h>

void setup()
{
    Serial.begin(115200);

    delay(3000);

    Serial.println();
    Serial.println("=================================");
    Serial.println("ESP8266 Receiver");
    Serial.println("=================================");

    WiFi.mode(WIFI_STA);

    Serial.print("MAC Address: ");
    Serial.println(WiFi.macAddress());
}

void loop()
{
    Serial.println("Receiver running...");
    delay(5000);
}