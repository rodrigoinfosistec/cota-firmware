#include "HcSr04Sensor.h"

namespace
{
    // Velocidade do som a ~20 °C: 343 m/s = 0,0343 cm/µs
    constexpr float SOUND_CM_PER_US = 0.0343f;

    // Tempo máximo de espera pelo eco, em µs (30000 µs ≈ 5 m de alcance)
    constexpr unsigned long ECHO_TIMEOUT_US = 30000UL;
} // namespace

HcSr04Sensor::HcSr04Sensor(uint8_t trigPin, uint8_t echoPin)
    : trigPin_(trigPin), echoPin_(echoPin) {}

void HcSr04Sensor::begin()
{
    pinMode(trigPin_, OUTPUT);
    pinMode(echoPin_, INPUT);
    digitalWrite(trigPin_, LOW);
}

DistanceReading HcSr04Sensor::read()
{
    // 1) Pulso de 10 µs no TRIG dispara a medição
    digitalWrite(trigPin_, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin_, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin_, LOW);

    // 2) Mede por quanto tempo o ECHO fica em HIGH (0 se estourar o timeout)
    unsigned long echoUs = pulseIn(echoPin_, HIGH, ECHO_TIMEOUT_US);

    if (echoUs == 0)
    {
        return {false, 0.0f};
    }

    // 3) Ida e volta: divide por 2
    return {true, (echoUs * SOUND_CM_PER_US) / 2.0f};
}