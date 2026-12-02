#pragma once

#include <Arduino.h>
#include "IOutput.h"

// Saída digital em um pino do ESP32.
// activeHigh = true: nível alto liga a carga (LED comum).
// activeHigh = false: nível baixo liga a carga (alguns módulos de relé).
class GpioOutput : public IOutput
{
public:
    GpioOutput(uint8_t pin, bool activeHigh = true);

    void begin() override;
    void set(bool on) override;
    bool isOn() const override;

private:
    uint8_t pin_;
    bool activeHigh_;
    bool on_;
};