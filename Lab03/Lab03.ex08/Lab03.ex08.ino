#include <WiFi.h>

// ===== credenciais do LAB =====
const char* ssid     = "LABS";
const char* password = "1234567";
// ==============================

#define LED_PIN 2                 // LED interno típico do ESP32
WiFiServer server(8080);
bool ledState = false;

void setLed(bool on) {
  ledState = on;
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
}

void sendHelp(WiFiClient &c) {
  c.println("Commands:");
  c.println("  ON       - turn LED on");
  c.println("  OFF      - turn LED off");
  c.println("  TOGGLE   - toggle LED");
  c.println("  STATUS   - show LED state");
  c.println("  HELP     - show this message");
  c.println("  EXIT     - close connection");
}

// lê 1 linha (até '\n') com pequeno timeout
bool readLine(WiFiClient &c, String &out, uint32_t timeout_ms = 2000) {
  out = "";
  uint32_t t0 = millis();
  while (millis() - t0 < timeout_ms) {
    while (c.available()) {
      char ch = c.read();
      if (ch == '\r') continue;
      if (ch == '\n') return true;
      if (out.length() < 1024) out += ch;
    }
    delay(1);
  }
  return out.length() > 0; // devolve o que tiver
}

void setup() {
  Serial.begin(9600);
  delay(1000);
  pinMode(LED_PIN, OUTPUT);
  setLed(false);

  Serial.println("\n[ex08] TCP LED Controller (porta 8080)");
  Serial.print("Connecting to "); Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print('.'); }
  Serial.println("\nWiFi connected!");
  Serial.print("IP address: "); Serial.println(WiFi.localIP());

  server.begin();
  Serial.println("Server listening on port 8080");
}

void loop() {
  WiFiClient client = server.available();
  if (!client) { delay(1); return; }

  Serial.print("Client connected: "); Serial.println(client.remoteIP());
  client.println("ESP32 LED server ready. Type HELP.");
  client.print("> ");

  uint32_t lastActive = millis();
  while (client.connected()) {
    String line;
    if (readLine(client, line, 10000)) {
      lastActive = millis();
      line.trim(); String cmd = line; cmd.toUpperCase();
      Serial.print("CMD: "); Serial.println(cmd);

      if (cmd == "ON") {
        setLed(true);  client.println("OK LED:On");
      } else if (cmd == "OFF") {
        setLed(false); client.println("OK LED:Off");
      } else if (cmd == "TOGGLE") {
        setLed(!ledState); client.println(ledState ? "OK LED:On" : "OK LED:Off");
      } else if (cmd == "STATUS") {
        client.println(ledState ? "LED:On" : "LED:Off");
      } else if (cmd == "HELP" || cmd == "?") {
        sendHelp(client);
      } else if (cmd == "EXIT" || cmd == "QUIT") {
        client.println("Bye!");
        break;
      } else if (cmd.length() == 0) {
        // só Enter
      } else {
        client.println("ERR Unknown command. Type HELP.");
      }
      client.print("> ");
    }

    // fecha se ficar inativo muito tempo
    if (millis() - lastActive > 120000) { // 2 min
      client.println("\nTimeout. Bye!");
      break;
    }
    delay(1);
  }

  client.stop();
  Serial.println("Client disconnected");
}
