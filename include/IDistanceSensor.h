#pragma once

// Resultado de uma leitura de distância.
// Se valid for false, o valor de distanceCm não deve ser usado.
struct DistanceReading
{
    bool valid;
    float distanceCm;
};

// Contrato que qualquer sensor de distância precisa cumprir.
// O resto do firmware conhece apenas esta interface, nunca o sensor concreto.
class IDistanceSensor
{
public:
    virtual ~IDistanceSensor() = default;

    // Configura o hardware. Chamar uma vez dentro do setup().
    virtual void begin() = 0;

    // Faz uma medição e devolve o resultado.
    virtual DistanceReading read() = 0;
};