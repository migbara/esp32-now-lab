# ESP-NOW Lab

Proyecto de pruebas de comunicación punto a punto con ESP-NOW entre un ESP32 y un ESP8266.

La idea es validar un flujo simple de mensajes sin usar Wi-Fi tradicional ni router:

- el ESP32 actúa como emisor/cliente
- el ESP8266 actúa como receptor y responde con `ACK`
- el ESP32 enciende una matriz de leds 5x5 cuando recibe la confirmación
- el ESP8266 parpadea el LED integrado cuando recibe un paquete

## Estructura

- `firmware/esp32-controller`: firmware del ESP32
- `firmware/esp8266-receiver`: firmware del ESP8266
- `firmware/esp32-controller/include/protocol.h`: definición de tipos de mensaje compartidos, todavía no usada directamente por los sketches actuales

## Cómo funciona

### ESP32 Controller

El sketch del ESP32:

- inicializa ESP-NOW en modo `WIFI_STA`
- registra un peer con la MAC del ESP8266
- envía el texto `HELLO` cada 5 segundos
- escucha respuestas `ACK`
- cuando llega `ACK`, enciende los 25 leds de la matriz en color verde durante 0,5 segundos

Archivo principal: `firmware/esp32-controller/src/main.cpp`

### ESP8266 Receiver

El sketch del ESP8266:

- inicializa ESP-NOW en modo `WIFI_STA`
- recibe mensajes del ESP32
- guarda la MAC del emisor para responderle directamente
- hace parpadear el LED integrado
- devuelve un mensaje `ACK`

Archivo principal: `firmware/esp8266-receiver/src/main.cpp`

## Requisitos de hardware

- 1 x ESP32
- 1 x ESP8266 compatible con ESP-NOW
- 1 matriz de leds 5x5 conectado al ESP32 (he usado un ESP32 micro:STEAMakers)
- cables USB para programar ambos microcontroladores

## Conexiones usadas en el código

### ESP32

- Matriz de leds data: GPIO 13
- número de LEDs: 25

### ESP8266

- usa el LED_BUILTIN para el parpadeo de confirmación

## Dependencias

### ESP32

En `firmware/esp32-controller/platformio.ini` se usa:

- framework Arduino
- `Adafruit NeoPixel`

### ESP8266

En `firmware/esp8266-receiver/platformio.ini` se usa:

- framework Arduino
- librerías incluidas por el core para `ESP8266WiFi` y `espnow`

## Configuración y carga

1. Abre cada carpeta de firmware como proyecto de PlatformIO.
2. Compila y sube el firmware correspondiente a cada placa.
3. Si tus puertos serie no coinciden con los del código, ajusta `upload_port` y `monitor_port` en cada `platformio.ini`.
4. Abre el monitor serie a `115200` baudios en ambos dispositivos.

Los puertos configurados actualmente en el proyecto son:

- ESP32: `/dev/ttyUSB1` (USB de mi portátil)
- ESP8266: `/dev/ttyUSB0` (USBC de mi portátil)

## Flujo de prueba

1. Enciende ambos dispositivos.
2. El ESP32 empieza a enviar `HELLO` cada 5 segundos.
3. El ESP8266 recibe el mensaje, enciende brevemente su LED y responde `ACK`.
4. El ESP32 recibe la confirmación y enciende la matriz de leds durante medio segundo.

## Notas

- La MAC del receptor está fijada en el firmware del ESP32 y debe coincidir con la MAC real del ESP8266.
- El proyecto usa mensajes de texto simples (`HELLO` y `ACK`) para facilitar las pruebas.
- `protocol.h` ya define una estructura mínima de protocolo, pero el código actual trabaja con `Message` local en cada sketch.


## Retrospectiva

Este proyecto ha servido para poner un punto de partida en el uso de microcontroladores ESP.

Con este proyecto se pretende ver las posibilidades de la tecnología ESP-NOW como sistema de comunicación entre dos placas ESP.


## Posibles mejoras futuras

Crear nuevas versiones, quizás en otros proyectos, donde añadamos actuadores, sensores y pantallas a los microcontroladores.

Alberto Moruriño (@Marshall100W) me pasó [este proyecto de github](https://github.com/Marshall100W/ESP-NOW) que sirve por ejemplo para ver qué alcance tiene ESP-NOW