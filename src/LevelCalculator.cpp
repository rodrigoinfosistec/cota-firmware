#include "LevelCalculator.h"

LevelCalculator::LevelCalculator(TankCalibration calibration)
    : calibration_(calibration) {}

float LevelCalculator::percentFromDistance(float distanceCm) const
{
    const float span = calibration_.emptyDistanceCm - calibration_.fullDistanceCm;

    // Calibração inválida (vazia não é maior que cheia): não há como calcular.
    if (span <= 0.0f)
    {
        return 0.0f;
    }

    float percent = (calibration_.emptyDistanceCm - distanceCm) / span * 100.0f;

    if (percent < 0.0f)
        percent = 0.0f;
    if (percent > 100.0f)
        percent = 100.0f;

    return percent;
}