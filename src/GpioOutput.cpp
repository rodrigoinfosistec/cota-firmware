#include "GpioOutput.h"

GpioOutput::GpioOutput(uint8_t pin, bool activeHigh)
    : pin_(pin), activeHigh_(activeHigh), on_(false) {}

void GpioOutput::begin()
{
    pinMode(pin_, OUTPUT);
    set(false); // sempre começa desligada
}

void GpioOutput::set(bool on)
{
    on_ = on;
    // Se a saída é ativa em alto, ligar = HIGH; se é ativa em baixo, ligar = LOW.
    digitalWrite(pin_, (on == activeHigh_) ? HIGH : LOW);
}

bool GpioOutput::isOn() const
{
    return on_;
}