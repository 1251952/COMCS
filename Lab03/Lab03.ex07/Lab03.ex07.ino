#include <WiFi.h>

// ===== credenciais do LAB =====
const char* ssid     = "LABS";
const char* password = "782edcwq#";
// ==============================

WiFiServer server(8080);

void setup() {
  Serial.begin(9600);
  Serial.println("\n[ex07] TCP Echo Server (porta 8080)");

  // Liga ao Wi-Fi
  Serial.print("Connecting to "); Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print('.');
  }
  Serial.println("\nWiFi connected!");
  Serial.print("IP address: "); Serial.println(WiFi.localIP());

  // Arranca servidor TCP
  server.begin();
  Serial.println("Server listening on port 8080");
}

void loop() {
  WiFiClient client = server.available();   // aguarda cliente

  if (client) {
    Serial.print("Client connected: ");
    Serial.println(client.remoteIP());

    client.setTimeout(50); // evita bloquear muito tempo
    while (client.connected()) {
      // lê tudo o que chegou
      while (client.available() > 0) {
        String req = client.readString();
        Serial.print(req);              // mostra no Serial
        client.print(req);              // ecoa de volta
      }
      // pequena folga de CPU
      delay(1);
    }

    client.stop();
    Serial.println("Client disconnected");
  }
}
