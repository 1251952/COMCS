#define LED_BUILTIN 2   // LED interno (podes mudar se for externo)
#define BUTTON_PIN 4    // Pino onde o botão está ligado

void setup() {
  delay(2000);
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // usa resistor pull-up interno
}

void loop() {
  int buttonState = digitalRead(BUTTON_PIN);

  if (buttonState == LOW) {           // LOW = botão premido
    digitalWrite(LED_BUILTIN, HIGH);
    Serial.println("Button:Pressed  LED:On");
  } else {
    digitalWrite(LED_BUILTIN, LOW);
    Serial.println("Button:Released  LED:Off");
  }

  delay(200); // pequeno atraso para estabilizar leitura
}
