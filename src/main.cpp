#include <Arduino.h>
#include "MedianDistanceSensor.h"
#include "LevelCalculator.h"
#include "GpioOutput.h"

#ifdef USE_FAKE_SENSOR
#include <math.h>
#include "FakeDistanceSensor.h"
#else
#include "HcSr04Sensor.h"
#endif

// Pinos (GPIO do ESP32). Evitamos pinos de boot (0, 2, 5, 12, 15).
constexpr uint8_t PIN_TRIG = 25;
constexpr uint8_t PIN_ECHO = 26;
constexpr uint8_t PIN_ALARM_LED = 27;

// Calibração PROVISÓRIA (simulação). No hardware real será medida com régua
// e guardada na memória do ESP32 (NVS).
constexpr float TANK_EMPTY_DISTANCE_CM = 150.0f;
constexpr float TANK_FULL_DISTANCE_CM = 30.0f;

// Alarme de nível alto: liga quando o nível chega a este valor (%).
constexpr float ALARM_ON_PERCENT = 90.0f;

// Filtro: 5 medições por leitura, 60 ms entre elas, mínimo de 3 válidas.
constexpr uint8_t FILTER_SAMPLES = 5;
constexpr uint16_t FILTER_INTERVAL_MS = 60;
constexpr uint8_t FILTER_MIN_VALID = 3;

#ifdef USE_FAKE_SENSOR
// Cada grupo de 5 valores é consumido por UMA leitura filtrada (FILTER_SAMPLES = 5).
// NAN representa "sem eco".
const float FAKE_SCRIPT[] = {
    // Grupo 1: estável -> mediana 100
    100,
    100,
    100,
    100,
    100,
    // Grupo 2: pico isolado de 250 -> mediana 100
    100,
    101,
    250,
    99,
    100,
    // Grupo 3: duas leituras sem eco, restam 3 válidas -> mediana 100
    100,
    NAN,
    100,
    NAN,
    101,
    // Grupo 4: só 2 válidas (menos que o mínimo de 3) -> leitura inválida
    NAN,
    NAN,
    NAN,
    100,
    100,
    // Grupo 5: pico enorme de 400 -> mediana 90
    90,
    91,
    89,
    90,
    400,
    // Grupo 6: caixa enchendo -> mediana 60
    60,
    61,
    59,
    60,
    60,
};
FakeDistanceSensor rawSensor(FAKE_SCRIPT, sizeof(FAKE_SCRIPT) / sizeof(FAKE_SCRIPT[0]));
#else
HcSr04Sensor rawSensor(PIN_TRIG, PIN_ECHO);
#endif

// Filtro por cima do sensor (real ou falso). O resto do código não sabe qual é.
MedianDistanceSensor filteredSensor(rawSensor, FILTER_SAMPLES, FILTER_INTERVAL_MS, FILTER_MIN_VALID);
IDistanceSensor &sensor = filteredSensor;

LevelCalculator level(TankCalibration{TANK_EMPTY_DISTANCE_CM, TANK_FULL_DISTANCE_CM});

// Saída do alarme de nível. Hoje é um LED; amanhã pode ser outro componente.
// Atenção: o nome "alarm" não serve, pois já existe na biblioteca C do sistema.
GpioOutput alarmLed(PIN_ALARM_LED);
IOutput &levelAlarmOutput = alarmLed;

void setup()
{
    Serial.begin(115200);
    sensor.begin();
    levelAlarmOutput.begin();

    Serial.println("Cota - Passo 4: LED de alarme de nível alto");
}

void loop()
{
    DistanceReading reading = sensor.read();

    if (!reading.valid)
    {
        // Sem leitura confiável: mantém o último estado do alarme (por enquanto).
        Serial.println("Leitura inválida (sensor sem resposta)");
    }
    else
    {
        float percent = level.percentFromDistance(reading.distanceCm);
        levelAlarmOutput.set(percent >= ALARM_ON_PERCENT);

        Serial.printf("distância: %.1f cm | nível: %.0f %% | alarme: %s\r\n",
                      reading.distanceCm, percent,
                      levelAlarmOutput.isOn() ? "LIGADO" : "desligado");
    }

    // delay() proposital, só por enquanto. Vamos eliminá-lo mais adiante.
    delay(500);
}