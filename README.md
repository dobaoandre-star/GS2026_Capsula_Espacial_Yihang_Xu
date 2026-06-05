# FIAP GS2026.1 - Sistema IoT para Monitoramento de Capsula Espacial

Projeto Wokwi: https://wokwi.com/projects/466018505946170369

## Componentes
- Arduino Uno
- DHT22 para temperatura
- LDR para luminosidade
- Potenciometro simulando vibracao
- LCD 16x2 I2C
- Buzzer e LED interno para alertas

## Regras de risco
- Temperatura segura: 18 C a 30 C
- Luminosidade segura: 20% a 85%
- Vibracao segura: ate 65%
- Risco >= 70%: CRITICO
- Risco >= 40%: ATENCAO
- Risco < 40%: NORMAL
