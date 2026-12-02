#include "FakeDistanceSensor.h"

#include <math.h>

FakeDistanceSensor::FakeDistanceSensor(const float *script, size_t length)
    : script_(script), length_(length), index_(0) {}

void FakeDistanceSensor::begin()
{
    // Nada a configurar: não há hardware.
}

DistanceReading FakeDistanceSensor::read()
{
    if (length_ == 0)
    {
        return {false, 0.0f};
    }

    float value = script_[index_];
    index_ = (index_ + 1) % length_;

    if (isnan(value))
    {
        return {false, 0.0f};
    }

    return {true, value};
}