/*
  FIAP - Global Solution 2026.1
  Computer Organization and Architecture
  Sistema IoT para Monitoramento de Capsula Espacial
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

#define DHTPIN 2
#define DHTTYPE DHT22

#define LDR_PIN A0
#define VIB_PIN A1
#define BUZZER_PIN 9
#define LED_STATUS 13

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

const float TEMP_MIN_SEGURA = 18.0;
const float TEMP_MAX_SEGURA = 30.0;
const int LUZ_MIN_SEGURA = 20;
const int LUZ_MAX_SEGURA = 85;
const int VIB_MAX_SEGURA = 65;

unsigned long ultimaTrocaTela = 0;
int telaAtual = 0;

int calcularPorcentagem(int leituraAnalogica) {
  return map(leituraAnalogica, 0, 1023, 0, 100);
}

String statusTemperatura(float temperatura) {
  if (isnan(temperatura)) return "ERRO";
  if (temperatura < TEMP_MIN_SEGURA) return "BAIXA";
  if (temperatura > TEMP_MAX_SEGURA) return "ALTA";
  return "OK";
}

String statusLuminosidade(int luzPct) {
  if (luzPct < LUZ_MIN_SEGURA) return "BAIXA";
  if (luzPct > LUZ_MAX_SEGURA) return "ALTA";
  return "OK";
}

String statusVibracao(int vibPct) {
  if (vibPct > VIB_MAX_SEGURA) return "CRITICA";
  return "OK";
}

int calcularRisco(float temp, int luzPct, int vibPct) {
  int risco = 0;

  if (isnan(temp)) {
    risco += 30;
  } else {
    if (temp < TEMP_MIN_SEGURA || temp > TEMP_MAX_SEGURA) risco += 30;
    if (temp < 10 || temp > 40) risco += 20;
  }

  if (luzPct < LUZ_MIN_SEGURA || luzPct > LUZ_MAX_SEGURA) risco += 20;
  if (vibPct > VIB_MAX_SEGURA) risco += 35;
  if (vibPct > 85) risco += 15;

  if (risco > 100) risco = 100;
  return risco;
}

String nivelRisco(int risco) {
  if (risco >= 70) return "CRITICO";
  if (risco >= 40) return "ATENCAO";
  return "NORMAL";
}

void acionarAlertas(int risco) {
  if (risco >= 70) {
    digitalWrite(LED_STATUS, HIGH);
    tone(BUZZER_PIN, 1200, 250);
  } else if (risco >= 40) {
    digitalWrite(LED_STATUS, millis() % 600 < 300 ? HIGH : LOW);
    tone(BUZZER_PIN, 700, 120);
  } else {
    digitalWrite(LED_STATUS, LOW);
    noTone(BUZZER_PIN);
  }
}

void mostrarTela(float temp, int luzPct, int vibPct, int risco) {
  if (millis() - ultimaTrocaTela > 2500) {
    telaAtual = (telaAtual + 1) % 3;
    ultimaTrocaTela = millis();
    lcd.clear();
  }

  lcd.setCursor(0, 0);
  lcd.print("Capsula Espacial");
  lcd.setCursor(0, 1);

  if (telaAtual == 0) {
    lcd.print("Temp:");
    if (isnan(temp)) {
      lcd.print("ERRO");
    } else {
      lcd.print(temp, 1);
      lcd.print("C ");
    }
    lcd.print(statusTemperatura(temp));
  }

  if (telaAtual == 1) {
    lcd.print("Luz:");
    lcd.print(luzPct);
    lcd.print("% V:");
    lcd.print(vibPct);
    lcd.print("%");
  }

  if (telaAtual == 2) {
    lcd.print("Risco:");
    lcd.print(risco);
    lcd.print("% ");
    lcd.print(nivelRisco(risco));
  }
}

void enviarSerial(float temp, int luzPct, int vibPct, int risco) {
  Serial.println("===== TELEMETRIA DA CAPSULA =====");

  Serial.print("Temperatura: ");
  Serial.print(temp);
  Serial.print(" C | Status: ");
  Serial.println(statusTemperatura(temp));

  Serial.print("Luminosidade: ");
  Serial.print(luzPct);
  Serial.print("% | Status: ");
  Serial.println(statusLuminosidade(luzPct));

  Serial.print("Vibracao: ");
  Serial.print(vibPct);
  Serial.print("% | Status: ");
  Serial.println(statusVibracao(vibPct));

  Serial.print("Risco operacional: ");
  Serial.print(risco);
  Serial.print("% | Nivel: ");
  Serial.println(nivelRisco(risco));

  Serial.println();
}

void setup() {
  Serial.begin(9600);

  dht.begin();

  lcd.init();
  lcd.backlight();

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_STATUS, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("FIAP GS 2026.1");

  lcd.setCursor(0, 1);
  lcd.print("Capsula IoT");

  delay(2000);
  lcd.clear();
}

void loop() {
  float temperatura = dht.readTemperature();

  int leituraLdr = analogRead(LDR_PIN);
  int leituraVib = analogRead(VIB_PIN);

  int luzPct = calcularPorcentagem(leituraLdr);
  int vibPct = calcularPorcentagem(leituraVib);

  int risco = calcularRisco(temperatura, luzPct, vibPct);

  mostrarTela(temperatura, luzPct, vibPct, risco);
  acionarAlertas(risco);
  enviarSerial(temperatura, luzPct, vibPct, risco);

  delay(1000);
}
