#define LED_BUILTIN 2  // LED interno típico no ESP32

void setup() {
  delay(2000);
  Serial.begin(9600);           // Tem de bater certo com o Serial Monitor
  pinMode(LED_BUILTIN, OUTPUT); // Configura o LED como saída
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH); // Liga LED
  Serial.println("LED:On");        // <-- pedido no ex03
  delay(2000);

  digitalWrite(LED_BUILTIN, LOW);  // Desliga LED
  Serial.println("LED:Off");       // <-- pedido no ex03
  delay(1000);
}
