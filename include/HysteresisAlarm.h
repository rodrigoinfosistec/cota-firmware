#pragma once

// Alarme com histerese: liga ao atingir o limite de ligar e só desliga
// ao descer até o limite de desligar. Entre os dois, mantém o estado.
// Classe pura: não depende do Arduino, então pode ser testada no PC.
class HysteresisAlarm
{
public:
    // onThreshold: liga quando o valor é >= onThreshold.
    // offThreshold: desliga quando o valor é <= offThreshold
    //               (deve ser menor que onThreshold).
    HysteresisAlarm(float onThreshold, float offThreshold);

    // Considera um novo valor e devolve o estado do alarme (true = ativo).
    bool update(float value);

    bool isActive() const;

private:
    float onThreshold_;
    float offThreshold_;
    bool active_;
};