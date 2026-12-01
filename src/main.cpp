#include <Arduino.h>
#include "HcSr04Sensor.h"
#include "MedianDistanceSensor.h"

// Pinos (GPIO do ESP32). Evitamos pinos de boot (0, 2, 5, 12, 15).
constexpr uint8_t PIN_TRIG = 25;
constexpr uint8_t PIN_ECHO = 26;

// Filtro: 5 medições por leitura, 60 ms entre elas, mínimo de 3 válidas.
constexpr uint8_t FILTER_SAMPLES = 5;
constexpr uint16_t FILTER_INTERVAL_MS = 60;
constexpr uint8_t FILTER_MIN_VALID = 3;

// Sensor físico + filtro por cima. Só estas linhas conhecem os componentes concretos.
HcSr04Sensor hcSr04(PIN_TRIG, PIN_ECHO);
MedianDistanceSensor filteredSensor(hcSr04, FILTER_SAMPLES, FILTER_INTERVAL_MS, FILTER_MIN_VALID);
IDistanceSensor &sensor = filteredSensor;

void setup()
{
    Serial.begin(115200);
    sensor.begin();
    Serial.println("Cota - Passo 3A: filtro por mediana");
}

void loop()
{
    DistanceReading reading = sensor.read();

    if (!reading.valid)
    {
        Serial.println("Leitura inválida (sensor sem resposta)");
    }
    else
    {
        Serial.printf("distância: %.1f cm\r\n", reading.distanceCm);
    }

    // delay() proposital, só por enquanto. Vamos eliminá-lo mais adiante.
    delay(500);
}