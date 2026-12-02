#include "HysteresisAlarm.h"

HysteresisAlarm::HysteresisAlarm(float onThreshold, float offThreshold)
    : onThreshold_(onThreshold), offThreshold_(offThreshold), active_(false)
{
    // Configuração inválida (desligar acima de ligar): sem faixa de histerese.
    if (offThreshold_ > onThreshold_)
    {
        offThreshold_ = onThreshold_;
    }
}

bool HysteresisAlarm::update(float value)
{
    if (!active_ && value >= onThreshold_)
    {
        active_ = true;
    }
    else if (active_ && value <= offThreshold_)
    {
        active_ = false;
    }
    return active_;
}

bool HysteresisAlarm::isActive() const
{
    return active_;
}