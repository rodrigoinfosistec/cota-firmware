# Cota firmware

Firmware do **Cota**, um monitor de nível de caixa d'água com ESP32 e sensor ultrassônico.
Escrito em C++ (Arduino framework) com PlatformIO e simulável no Wokwi, sem precisar de hardware.

> **Status:** em desenvolvimento. Este repositório é construído passo a passo, do mais simples ao mais completo.

## O que já funciona

- [x] Leitura do HC-SR04 (simulada no Wokwi)
- [x] Sensor atrás de uma interface (`IDistanceSensor`), para trocar de componente sem mexer no resto do código
- [ ] Filtro por mediana e conversão da distância em % de nível, com calibração
- [ ] Alarme local: LEDs, buzzer e botão de silenciar
- [ ] Hardware real (protoboard, depois placa perfurada)
- [ ] Comunicação com a API e token de dispositivo

## Como rodar a simulação

Pré-requisitos: [VS Code](https://code.visualstudio.com/) com as extensões **PlatformIO IDE** e **Wokwi for VS Code**.

1. Abra esta pasta no VS Code.
2. Compile: `Ctrl+Alt+B` (ou o ✓ da barra azul do PlatformIO).
3. Inicie a simulação: `F1` → **Wokwi: Start Simulator**.
4. Clique no sensor HC-SR04 no desenho do circuito e mova o controle de distância.

## Ligações (ESP32 DevKit V1)

| HC-SR04 | ESP32 |
|---|---|
| VCC | VIN (5 V) |
| GND | GND |
| TRIG | GPIO 25 |
| ECHO | GPIO 26 |

No hardware real, o `ECHO` do HC-SR04 sai em 5 V e o ESP32 aceita 3,3 V. Use um divisor resistivo (por exemplo 1 kΩ em série e 2 kΩ para o GND) antes de ligar no GPIO 26.

## Estrutura

```text
include/   Interfaces e cabeçalhos (IDistanceSensor, HcSr04Sensor)
src/       Implementações e o main.cpp
diagram.json, wokwi.toml   Circuito e configuração do simulador
platformio.ini             Configuração do projeto
```

## Segredos

Credenciais de Wi-Fi e tokens ficarão em `include/secrets.h`, que está no `.gitignore` e nunca deve ser versionado.

## Licença

[MIT](LICENSE)