#pragma once

#include <stdint.h>

// Gera o padrão de bipes (liga X ms, desliga Y ms) sem nunca esperar.
// Recebe "o alarme está ativo?" e o horário a cada volta do loop e responde
// se o buzzer deve estar ligado agora. Não depende do Arduino.
class BeepPattern
{
public:
    BeepPattern(uint16_t onMs, uint16_t offMs);

    // Chamar a cada volta do loop. Devolve true se o buzzer deve estar ligado.
    bool update(bool active, uint32_t nowMs);

private:
    uint16_t onMs_;
    uint16_t offMs_;
    bool wasActive_;
    bool beepOn_;
    uint32_t phaseStartMs_;
};