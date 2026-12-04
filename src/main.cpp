#include <Arduino.h>
#include "DistanceSampler.h"
#include "LevelCalculator.h"
#include "HysteresisAlarm.h"
#include "BeepPattern.h"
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
constexpr uint8_t PIN_BUZZER = 32;

// Calibração PROVISÓRIA (simulação). No hardware real será medida com régua
// e guardada na memória do ESP32 (NVS).
constexpr float TANK_EMPTY_DISTANCE_CM = 150.0f;
constexpr float TANK_FULL_DISTANCE_CM = 30.0f;

// Alarme de nível alto com histerese: liga em 90 % e só desliga em 85 %.
constexpr float ALARM_ON_PERCENT = 90.0f;
constexpr float ALARM_OFF_PERCENT = 85.0f;

// Padrão do buzzer enquanto o alarme está ativo: 200 ms ligado, 800 ms desligado.
constexpr uint16_t BEEP_ON_MS = 200;
constexpr uint16_t BEEP_OFF_MS = 800;

// Amostragem: 5 medições por leitura, 60 ms entre elas, mínimo de 3 válidas,
// e uma nova leitura filtrada a cada 500 ms.
constexpr uint8_t FILTER_SAMPLES = 5;
constexpr uint16_t SAMPLE_INTERVAL_MS = 60;
constexpr uint8_t FILTER_MIN_VALID = 3;
constexpr uint16_t READING_PERIOD_MS = 500;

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
    // Grupos 7 a 10: nível oscilando em volta do limite de 90 %
    // (41 cm = ~91 % e 43 cm = ~89 %), como numa superfície com ondas.
    41,
    41,
    41,
    41,
    41,
    43,
    43,
    43,
    43,
    43,
    41,
    41,
    41,
    41,
    41,
    43,
    43,
    43,
    43,
    43,
};
FakeDistanceSensor rawSensor(FAKE_SCRIPT, sizeof(FAKE_SCRIPT) / sizeof(FAKE_SCRIPT[0]));
#else
HcSr04Sensor rawSensor(PIN_TRIG, PIN_ECHO);
#endif

// Amostrador não bloqueante por cima do sensor (real ou falso).
DistanceSampler sampler(rawSensor, FILTER_SAMPLES, SAMPLE_INTERVAL_MS,
                        FILTER_MIN_VALID, READING_PERIOD_MS);

LevelCalculator level(TankCalibration{TANK_EMPTY_DISTANCE_CM, TANK_FULL_DISTANCE_CM});

// Regra do alarme (com histerese) e o estado dela. A regra manda nas saídas.
// Atenção: o nome "alarm" não serve, pois já existe na biblioteca C do sistema.
HysteresisAlarm highLevelRule(ALARM_ON_PERCENT, ALARM_OFF_PERCENT);
bool levelAlarmActive = false;

// Saídas físicas: LED (aceso o tempo todo) e buzzer (em bipes).
GpioOutput alarmLed(PIN_ALARM_LED);
IOutput &levelAlarmOutput = alarmLed;
GpioOutput buzzer(PIN_BUZZER);
IOutput &buzzerOutput = buzzer;
BeepPattern beepPattern(BEEP_ON_MS, BEEP_OFF_MS);

// Conta quantas voltas o loop deu entre duas leituras (prova de que não trava).
uint32_t loopTurns = 0;

// Para registrar no terminal cada mudança do buzzer (prova do padrão de bipes).
bool lastBuzzerOn = false;

void setup()
{
    Serial.begin(115200);
    sampler.begin();
    levelAlarmOutput.begin();
    buzzerOutput.begin();

    Serial.println("Cota - Passo 7: buzzer com padrao de bipes");
}

void loop()
{
    loopTurns++;
    uint32_t nowMs = millis();

    // A cada volta, o amostrador decide sozinho se já é hora de medir.
    sampler.update(nowMs);

    if (sampler.hasNewReading())
    {
        DistanceReading reading = sampler.takeReading();

        if (!reading.valid)
        {
            // Sem leitura confiável: mantém o último estado do alarme (por enquanto).
            Serial.printf("Leitura inválida (sensor sem resposta) | voltas do loop: %lu\r\n",
                          static_cast<unsigned long>(loopTurns));
        }
        else
        {
            float percent = level.percentFromDistance(reading.distanceCm);
            levelAlarmActive = highLevelRule.update(percent);
            levelAlarmOutput.set(levelAlarmActive);

            Serial.printf("distância: %.1f cm | nível: %.0f %% | alarme: %s | voltas do loop: %lu\r\n",
                          reading.distanceCm, percent,
                          levelAlarmActive ? "LIGADO" : "desligado",
                          static_cast<unsigned long>(loopTurns));
        }

        loopTurns = 0;
    }

    // Todo giro do loop: o padrão de bipes decide se o buzzer está ligado agora.
    buzzerOutput.set(beepPattern.update(levelAlarmActive, nowMs));

    if (buzzerOutput.isOn() != lastBuzzerOn)
    {
        lastBuzzerOn = buzzerOutput.isOn();
        Serial.printf("  buzzer: %s (t=%lu ms)\r\n", lastBuzzerOn ? "LIGADO" : "desligado",
                      static_cast<unsigned long>(nowMs));
    }

    // Cede a CPU por 1 ms para não girar à toa. O loop continua rodando centenas
    // de vezes por segundo, então o buzzer e o botão (próximos passos) terão a vez.
    delay(1);
}