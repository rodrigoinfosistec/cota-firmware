#pragma once

#include <stdint.h>
#include "IDistanceSensor.h"

// Decorador que torna qualquer IDistanceSensor mais robusto:
// faz várias medições e devolve a mediana das válidas.
class MedianDistanceSensor : public IDistanceSensor
{
public:
    static constexpr uint8_t MAX_SAMPLES = 15;

    // inner: sensor real que será consultado
    // samples: quantas medições por leitura (1 a MAX_SAMPLES)
    // intervalMs: pausa entre medições (o HC-SR04 pede ~60 ms)
    // minValidSamples: mínimo de medições válidas para aceitar o resultado
    MedianDistanceSensor(IDistanceSensor &inner, uint8_t samples,
                         uint16_t intervalMs, uint8_t minValidSamples);

    void begin() override;
    DistanceReading read() override;

private:
    IDistanceSensor &inner_;
    uint8_t samples_;
    uint16_t intervalMs_;
    uint8_t minValidSamples_;
};