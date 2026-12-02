#pragma once

// Medidas de referência da caixa, em centímetros, a partir do sensor até a água.
struct TankCalibration
{
    float emptyDistanceCm; // distância com a caixa vazia (0 %)
    float fullDistanceCm;  // distância com a caixa cheia (100 %)
};

// Converte a distância medida em nível percentual.
// Classe pura: não depende do Arduino, então pode ser testada no PC.
class LevelCalculator
{
public:
    explicit LevelCalculator(TankCalibration calibration);

    // Devolve o nível de 0 a 100 %. Valores fora da faixa são limitados.
    float percentFromDistance(float distanceCm) const;

private:
    TankCalibration calibration_;
};