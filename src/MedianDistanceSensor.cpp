#include "MedianDistanceSensor.h"

#include <Arduino.h>

namespace
{
    // Ordenação por inserção: simples e ótima para poucos elementos.
    void sortAscending(float *values, uint8_t count)
    {
        for (uint8_t i = 1; i < count; i++)
        {
            float key = values[i];
            int16_t j = static_cast<int16_t>(i) - 1;
            while (j >= 0 && values[j] > key)
            {
                values[j + 1] = values[j];
                j--;
            }
            values[j + 1] = key;
        }
    }
} // namespace

MedianDistanceSensor::MedianDistanceSensor(IDistanceSensor &inner, uint8_t samples,
                                           uint16_t intervalMs, uint8_t minValidSamples)
    : inner_(inner),
      samples_(samples),
      intervalMs_(intervalMs),
      minValidSamples_(minValidSamples)
{
    // Garante valores seguros mesmo com configuração errada.
    if (samples_ < 1)
        samples_ = 1;
    if (samples_ > MAX_SAMPLES)
        samples_ = MAX_SAMPLES;
    if (minValidSamples_ < 1)
        minValidSamples_ = 1;
    if (minValidSamples_ > samples_)
        minValidSamples_ = samples_;
}

void MedianDistanceSensor::begin()
{
    inner_.begin();
}

DistanceReading MedianDistanceSensor::read()
{
    float values[MAX_SAMPLES];
    uint8_t validCount = 0;

    for (uint8_t i = 0; i < samples_; i++)
    {
        DistanceReading reading = inner_.read();
        if (reading.valid)
        {
            values[validCount++] = reading.distanceCm;
        }
        if (i + 1 < samples_)
        {
            delay(intervalMs_);
        }
    }

    // Poucas leituras válidas: não confiamos no resultado.
    if (validCount < minValidSamples_)
    {
        return {false, 0.0f};
    }

    sortAscending(values, validCount);

    // Mediana: valor do meio (ou média dos dois do meio, se a contagem for par).
    float median;
    if (validCount % 2 == 1)
    {
        median = values[validCount / 2];
    }
    else
    {
        median = (values[validCount / 2 - 1] + values[validCount / 2]) / 2.0f;
    }

    return {true, median};
}