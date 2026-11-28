#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

// ========================================
// PINOS
// ========================================

#define DHTPIN 4
#define DHTTYPE DHT22

#define MQ2PIN 33
#define LEDPIN 26

// ========================================
// LIMITE EXPERIMENTAL DO MQ2
// ========================================

#define GAS_THRESHOLD 3000

// ========================================
// WI-FI
// ========================================

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ========================================
// MQTT
// ========================================

const char* MQTT_BROKER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char* MQTT_TOPIC = "estefanno/estacao/monitoramento";

// ========================================
// OBJETOS
// ========================================

DHT dht(DHTPIN, DHTTYPE);

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// ========================================
// CONEXÃO WI-FI
// ========================================

void conectarWiFi() {

  Serial.print("Conectando ao Wi-Fi");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi conectado!");

  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

// ========================================
// CONEXÃO MQTT
// ========================================

void conectarMQTT() {

  while (!mqttClient.connected()) {

    Serial.print("Conectando ao MQTT...");

    String clientId = "ESP32-Estacao-";
    clientId += String(random(0xffff), HEX);

    if (mqttClient.connect(clientId.c_str())) {

      Serial.println(" conectado!");

    } else {

      Serial.print(" falhou. Estado: ");
      Serial.println(mqttClient.state());

      delay(2000);
    }
  }
}

// ========================================
// SETUP
// ========================================

void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("================================");
  Serial.println("ESTACAO DE MONITORAMENTO");
  Serial.println("================================");

  // Inicializa DHT
  dht.begin();

  // Configura LED
  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, LOW);

  // Conecta Wi-Fi
  conectarWiFi();

  // Configura MQTT
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);

  // Conecta MQTT
  conectarMQTT();

  Serial.println("Sistema iniciado!");
  Serial.println("--------------------------------");
}

// ========================================
// LOOP
// ========================================

void loop() {

  // Verifica conexão MQTT
  if (!mqttClient.connected()) {
    conectarMQTT();
  }

  mqttClient.loop();

  // ======================================
  // LEITURA DOS SENSORES
  // ======================================

  float temperatura = dht.readTemperature();
  float umidade = dht.readHumidity();

  int gasValue = analogRead(MQ2PIN);

  // Verifica se o DHT respondeu
  if (isnan(temperatura) || isnan(umidade)) {

    Serial.println("Erro ao ler o DHT22.");

    delay(2000);

    return;
  }

  // ======================================
  // VERIFICAÇÃO DO MQ2
  // ======================================

  bool alerta = gasValue > GAS_THRESHOLD;

  if (alerta) {

    digitalWrite(LEDPIN, HIGH);

  } else {

    digitalWrite(LEDPIN, LOW);
  }

  // ======================================
  // STATUS
  // ======================================

  String status;

  if (alerta) {
    status = "alerta";
  } else {
    status = "normal";
  }

  // ======================================
  // EXIBE NO MONITOR SERIAL
  // ======================================

  Serial.println();

  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.println(" °C");

  Serial.print("Umidade: ");
  Serial.print(umidade);
  Serial.println(" %");

  Serial.print("MQ2: ");
  Serial.println(gasValue);

  Serial.print("Status: ");
  Serial.println(status);

  // ======================================
  // CRIA MENSAGEM JSON
  // ======================================

  String mensagem = "{";
  mensagem += "\"temperatura\":";
  mensagem += String(temperatura, 2);
  mensagem += ",";
  mensagem += "\"umidade\":";
  mensagem += String(umidade, 2);
  mensagem += ",";
  mensagem += "\"mq2\":";
  mensagem += String(gasValue);
  mensagem += ",";
  mensagem += "\"status\":\"";
  mensagem += status;
  mensagem += "\"";
  mensagem += "}";

  // ======================================
  // PUBLICA NO MQTT
  // ======================================

  mqttClient.publish(MQTT_TOPIC, mensagem.c_str());

  Serial.print("MQTT publicado: ");
  Serial.println(mensagem);

  Serial.println("--------------------------------");

  delay(5000);
}