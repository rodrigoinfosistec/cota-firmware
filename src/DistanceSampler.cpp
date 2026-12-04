#include "DistanceSampler.h"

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

DistanceSampler::DistanceSampler(IDistanceSensor &sensor, uint8_t samples,
                                 uint16_t sampleIntervalMs, uint8_t minValidSamples,
                                 uint16_t readingPeriodMs)
    : sensor_(sensor),
      samples_(samples),
      sampleIntervalMs_(sampleIntervalMs),
      minValidSamples_(minValidSamples),
      readingPeriodMs_(readingPeriodMs),
      sampleCount_(0),
      validCount_(0),
      collecting_(false),
      started_(false),
      cycleStartMs_(0),
      lastSampleMs_(0),
      hasNew_(false),
      last_{false, 0.0f}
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

void DistanceSampler::begin()
{
    sensor_.begin();
}

void DistanceSampler::update(uint32_t nowMs)
{
    if (!collecting_)
    {
        // Espera o período entre leituras antes de começar um novo ciclo.
        // A subtração sem sinal funciona certo mesmo quando o millis() dá a volta.
        if (started_ && (nowMs - cycleStartMs_) < readingPeriodMs_)
        {
            return;
        }
        collecting_ = true;
        started_ = true;
        cycleStartMs_ = nowMs;
        sampleCount_ = 0;
        validCount_ = 0;
        lastSampleMs_ = nowMs - sampleIntervalMs_; // a primeira medição sai já
    }

    if ((nowMs - lastSampleMs_) < sampleIntervalMs_)
    {
        return;
    }
    lastSampleMs_ = nowMs;

    DistanceReading reading = sensor_.read();
    if (reading.valid)
    {
        values_[validCount_++] = reading.distanceCm;
    }
    sampleCount_++;

    if (sampleCount_ >= samples_)
    {
        finishCycle();
    }
}

void DistanceSampler::finishCycle()
{
    collecting_ = false;
    hasNew_ = true;

    // Poucas leituras válidas: não confiamos no resultado.
    if (validCount_ < minValidSamples_)
    {
        last_ = {false, 0.0f};
        return;
    }

    sortAscending(values_, validCount_);

    // Mediana: valor do meio (ou média dos dois do meio, se a contagem for par).
    float median;
    if (validCount_ % 2 == 1)
    {
        median = values_[validCount_ / 2];
    }
    else
    {
        median = (values_[validCount_ / 2 - 1] + values_[validCount_ / 2]) / 2.0f;
    }

    last_ = {true, median};
}

bool DistanceSampler::hasNewReading() const
{
    return hasNew_;
}

DistanceReading DistanceSampler::takeReading()
{
    hasNew_ = false;
    return last_;
}