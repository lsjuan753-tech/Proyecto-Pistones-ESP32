#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "TU_WIFI";
const char* password = "TU_PASSWORD";

const char* mqtt_server = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient client(espClient);

int piston1 = 18;
int piston2 = 19;

void setup_wifi() {
  delay(10);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32_pistones")) {
      // conectado
    } else {
      delay(500);
    }
  }
}

void setup() {
  pinMode(piston1, OUTPUT);
  pinMode(piston2, OUTPUT);

  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // 🔹 Pistón 1 (LED 1)
  digitalWrite(piston1, HIGH);
  client.publish("maquina/piston1", "ACTIVO");
  delay(2000);

  digitalWrite(piston1, LOW);
  client.publish("maquina/piston1", "INACTIVO");

  // 🔹 Pistón 2 (LED 2)
  digitalWrite(piston2, HIGH);
  client.publish("maquina/piston2", "ACTIVO");
  delay(2000);

  digitalWrite(piston2, LOW);
  client.publish("maquina/piston2", "INACTIVO");

  delay(1000);
}
