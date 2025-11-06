#include <Arduino.h>

#ifndef LED_BUILTIN
#define LED_BUILTIN 2      // LED interno típico no ESP32
#endif

#if defined(ARDUINO_ARCH_ESP32)
  #define POT_PIN 34       // ADC do ESP32 (0–4095)
#else
  #define POT_PIN A0       // fallback para placas AVR (0–1023)
#endif

void setup() {
  delay(2000);
  Serial.begin(9600);
#if defined(ARDUINO_ARCH_ESP32)
  analogReadResolution(12); // 0–4095 no ESP32
#endif
  pinMode(LED_BUILTIN, OUTPUT);

  Serial.println("\n[ex06] Potenciómetro controla brilho (analogWrite)");
  Serial.print("POT_PIN="); Serial.println(POT_PIN);
}

void loop() {
  int adc = analogRead(POT_PIN);

#if defined(ARDUINO_ARCH_ESP32)
  int pwm = map(adc, 0, 4095, 0, 255);
#else
  int pwm = map(adc, 0, 1023, 0, 255);
#endif

  analogWrite(LED_BUILTIN, pwm);  // no ESP32 usa LEDC automaticamente

  Serial.print("ADC="); Serial.print(adc);
  Serial.print("  PWM="); Serial.println(pwm);
  delay(100);
}
