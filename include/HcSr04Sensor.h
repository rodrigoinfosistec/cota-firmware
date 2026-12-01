#pragma once

#include <Arduino.h>
#include "IDistanceSensor.h"

// Adaptador do sensor ultrassônico HC-SR04.
class HcSr04Sensor : public IDistanceSensor
{
public:
    HcSr04Sensor(uint8_t trigPin, uint8_t echoPin);

    void begin() override;
    DistanceReading read() override;

private:
    uint8_t trigPin_;
    uint8_t echoPin_;
};