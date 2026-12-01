#include <Arduino.h>

// Pinos (GPIO do ESP32). Evitamos pinos de boot (0, 2, 5, 12, 15).
constexpr uint8_t PIN_TRIG = 25;
constexpr uint8_t PIN_ECHO = 26;

// Velocidade do som a ~20 °C: 343 m/s = 0,0343 cm/µs
constexpr float SOUND_CM_PER_US = 0.0343f;

// Tempo máximo de espera pelo eco, em µs (30000 µs ≈ 5 m de alcance)
constexpr unsigned long ECHO_TIMEOUT_US = 30000UL;

void setup()
{
    Serial.begin(115200);

    pinMode(PIN_TRIG, OUTPUT);
    pinMode(PIN_ECHO, INPUT);
    digitalWrite(PIN_TRIG, LOW);

    Serial.println("Cota - Passo 1: leitura bruta do HC-SR04");
}

void loop()
{
    // 1) Pulso de 10 µs no TRIG dispara a medição
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);

    // 2) Mede por quanto tempo o ECHO fica em HIGH (retorna 0 se estourar o timeout)
    unsigned long echoUs = pulseIn(PIN_ECHO, HIGH, ECHO_TIMEOUT_US);

    if (echoUs == 0)
    {
        Serial.println("Sem eco (timeout)");
    }
    else
    {
        // 3) Ida e volta: divide por 2
        float distanceCm = (echoUs * SOUND_CM_PER_US) / 2.0f;
        Serial.printf("eco: %lu us -> distância: %.1f cm\n", echoUs, distanceCm);
    }

    // Aqui o delay() é proposital, só para aprendizado. Vamos eliminá-lo mais adiante.
    delay(500);
}