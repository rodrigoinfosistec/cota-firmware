#include <Arduino.h>
#include "HcSr04Sensor.h"

// Pinos (GPIO do ESP32). Evitamos pinos de boot (0, 2, 5, 12, 15).
constexpr uint8_t PIN_TRIG = 25;
constexpr uint8_t PIN_ECHO = 26;

// Único ponto do firmware que conhece o sensor concreto.
// Para trocar de sensor, basta mudar esta linha.
HcSr04Sensor hcSr04(PIN_TRIG, PIN_ECHO);
IDistanceSensor &sensor = hcSr04;

void setup()
{
    Serial.begin(115200);
    sensor.begin();
    Serial.println("Cota - Passo 2: sensor atrás de uma interface");
}

void loop()
{
    DistanceReading reading = sensor.read();

    if (!reading.valid)
    {
        Serial.println("Sem eco (timeout)");
    }
    else
    {
        Serial.printf("distância: %.1f cm\r\n", reading.distanceCm);
    }

    // delay() proposital, só por enquanto. Vamos eliminá-lo mais adiante.
    delay(500);
}