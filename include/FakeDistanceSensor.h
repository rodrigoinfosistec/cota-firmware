#pragma once

#include <stddef.h>
#include "IDistanceSensor.h"

// Sensor falso para testes e demonstrações.
// Devolve, em ciclo, os valores de uma sequência programada.
// Um valor NAN na sequência representa "sem eco" (leitura inválida).
class FakeDistanceSensor : public IDistanceSensor
{
public:
    FakeDistanceSensor(const float *script, size_t length);

    void begin() override;
    DistanceReading read() override;

private:
    const float *script_;
    size_t length_;
    size_t index_;
};