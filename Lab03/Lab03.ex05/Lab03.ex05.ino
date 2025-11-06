#define LED_BUILTIN 2     // LED interno do ESP32 (normalmente GPIO 2)
#define BUTTON_PIN 22     // botão ligado a GND, usa INPUT_PULLUP

bool ledState = false;        // guarda estado atual do LED
bool lastButtonState = HIGH;  // HIGH = não premido (INPUT_PULLUP)
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50; // 50 ms para estabilizar

void setup() {
  delay(2000);                 // tempo para o Serial iniciar
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.println("\n[ex05] Ready");
  Serial.print("BUTTON_PIN="); Serial.println(BUTTON_PIN);
  Serial.print("LED_PIN=");    Serial.println(LED_BUILTIN);
  Serial.println("Premido = LOW (INPUT_PULLUP ativo).");
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  // Se o estado mudou, reinicia temporização de debounce
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  // Só reage após tempo de debounce
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // Detecta transição de HIGH -> LOW (botão premido)
    if (reading == LOW && lastButtonState == HIGH) {
      ledState = !ledState;                 // alterna LED
      digitalWrite(LED_BUILTIN, ledState);  // atualiza LED
      Serial.print("LED:");
      Serial.println(ledState ? "On" : "Off");
    }
  }

  lastButtonState = reading;
}
