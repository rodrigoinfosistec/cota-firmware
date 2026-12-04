#pragma once

#include <stdint.h>
#include "IDistanceSensor.h"

// Amostrador não bloqueante: a cada volta do loop recebe o horário atual e,
// quando chega a hora, tira UMA medição do sensor. Ao juntar N medições,
// entrega a mediana das válidas. Nunca fica esperando com delay().
class DistanceSampler
{
public:
    static constexpr uint8_t MAX_SAMPLES = 15;

    // sensor: sensor de medição única (real ou falso)
    // samples: medições por leitura filtrada (1 a MAX_SAMPLES)
    // sampleIntervalMs: pausa entre medições (o HC-SR04 pede ~60 ms)
    // minValidSamples: mínimo de medições válidas para aceitar o resultado
    // readingPeriodMs: de quanto em quanto tempo começa uma nova leitura filtrada
    DistanceSampler(IDistanceSensor &sensor, uint8_t samples, uint16_t sampleIntervalMs,
                    uint8_t minValidSamples, uint16_t readingPeriodMs);

    void begin();

    // Chamar a cada volta do loop, passando millis().
    void update(uint32_t nowMs);

    // Há uma leitura filtrada nova, ainda não retirada?
    bool hasNewReading() const;

    // Retira a leitura filtrada e marca como consumida.
    DistanceReading takeReading();

private:
    void finishCycle();

    IDistanceSensor &sensor_;
    uint8_t samples_;
    uint16_t sampleIntervalMs_;
    uint8_t minValidSamples_;
    uint16_t readingPeriodMs_;

    float values_[MAX_SAMPLES];
    uint8_t sampleCount_; // medições já tiradas neste ciclo
    uint8_t validCount_;  // quantas delas foram válidas
    bool collecting_;     // estamos no meio de um ciclo?
    bool started_;        // algum ciclo já começou?
    uint32_t cycleStartMs_;
    uint32_t lastSampleMs_;
    bool hasNew_;
    DistanceReading last_;
};