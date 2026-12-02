#pragma once

// Contrato de uma saída digital liga/desliga (LED, buzzer, relé...).
// O resto do firmware conhece apenas esta interface.
class IOutput
{
public:
    virtual ~IOutput() = default;

    // Configura o hardware. A saída começa DESLIGADA (estado seguro).
    virtual void begin() = 0;

    // Liga ou desliga a saída.
    virtual void set(bool on) = 0;

    // Estado atual da saída.
    virtual bool isOn() const = 0;
};