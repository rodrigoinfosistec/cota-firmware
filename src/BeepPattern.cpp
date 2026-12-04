#include "BeepPattern.h"

BeepPattern::BeepPattern(uint16_t onMs, uint16_t offMs)
    : onMs_(onMs < 1 ? 1 : onMs),
      offMs_(offMs < 1 ? 1 : offMs),
      wasActive_(false),
      beepOn_(false),
      phaseStartMs_(0) {}

bool BeepPattern::update(bool active, uint32_t nowMs)
{
    // Alarme inativo: silêncio e zera o padrão.
    if (!active)
    {
        wasActive_ = false;
        beepOn_ = false;
        return false;
    }

    // Alarme acabou de ficar ativo: o primeiro bipe começa já.
    if (!wasActive_)
    {
        wasActive_ = true;
        beepOn_ = true;
        phaseStartMs_ = nowMs;
        return true;
    }

    // A subtração sem sinal funciona certo mesmo quando o millis() dá a volta.
    uint32_t elapsed = nowMs - phaseStartMs_;
    if (beepOn_)
    {
        if (elapsed >= onMs_)
        {
            beepOn_ = false;
            phaseStartMs_ = nowMs;
        }
    }
    else
    {
        if (elapsed >= offMs_)
        {
            beepOn_ = true;
            phaseStartMs_ = nowMs;
        }
    }
    return beepOn_;
}