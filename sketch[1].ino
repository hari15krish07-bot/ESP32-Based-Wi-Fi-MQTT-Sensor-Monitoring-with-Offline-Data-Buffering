/*
  Project: ESP32 Wi-Fi MQTT Sensor Monitoring with Offline Data Buffering
  Board: ESP32 DevKit
  Sensor: DHT22
  Data: Temperature and humidity
  Buffer: RAM-based circular queue (up to 50 readings)
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// Wi-Fi settings for Wokwi
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// Public MQTT broker for demonstration only (unencrypted)
const char* MQTT_HOST = "broker.hivemq.com";
const uint16_t MQTT_PORT = 1883;
const char* MQTT_TOPIC = "esp32/offline/sensor/demo-your-unique-id";

#define DHT_PIN 15
#define DHT_TYPE DHT22

const uint32_t SENSOR_INTERVAL_MS = 5000;
const uint32_t WIFI_RETRY_INTERVAL_MS = 5000;
const uint32_t MQTT_RETRY_INTERVAL_MS = 5000;
const size_t BUFFER_CAPACITY = 50;

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient networkClient;
PubSubClient mqttClient(networkClient);

struct SensorReading {
  float temperature;
  float humidity;
  uint32_t sequence;
};

SensorReading readingBuffer[BUFFER_CAPACITY];
size_t bufferHead = 0;   // Oldest queued reading
size_t bufferTail = 0;   // Next free position
size_t bufferCount = 0;
uint32_t nextSequence = 1;

uint32_t lastSensorRead = 0;
uint32_t lastWiFiAttempt = 0;
uint32_t lastMqttAttempt = 0;

void enqueueReading(float temperature, float humidity) {
  // If full, discard the oldest reading to make room for the newest.
  if (bufferCount == BUFFER_CAPACITY) {
    bufferHead = (bufferHead + 1) % BUFFER_CAPACITY;
    bufferCount--;
    Serial.println("WARNING: Buffer full; oldest reading discarded.");
  }

  readingBuffer[bufferTail] = {temperature, humidity, nextSequence++};
  bufferTail = (bufferTail + 1) % BUFFER_CAPACITY;
  bufferCount++;

  Serial.print("Reading buffered. Queue size: ");
  Serial.println(bufferCount);
}

void maintainWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  const uint32_t now = millis();
  if (now - lastWiFiAttempt < WIFI_RETRY_INTERVAL_MS) return;

  lastWiFiAttempt = now;
  Serial.println("Wi-Fi disconnected. Attempting reconnection...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void maintainMQTT() {
  if (WiFi.status() != WL_CONNECTED || mqttClient.connected()) return;

  const uint32_t now = millis();
  if (now - lastMqttAttempt < MQTT_RETRY_INTERVAL_MS) return;

  lastMqttAttempt = now;
  String clientId = "ESP32-" + String((uint32_t)ESP.getEfuseMac(), HEX);

  Serial.print("Connecting to MQTT broker... ");
  if (mqttClient.connect(clientId.c_str())) {
    Serial.println("connected.");
  } else {
    Serial.print("failed, state = ");
    Serial.println(mqttClient.state());
  }
}

void collectSensorReading() {
  const float humidity = dht.readHumidity();
  const float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("ERROR: DHT22 reading failed; sample not queued.");
    return;
  }

  Serial.printf("Temperature: %.2f C | Humidity: %.2f %%\n",
                temperature, humidity);

  // Queue first, then publish from the queue. This keeps readings available
  // if the network is offline or publishing fails.
  enqueueReading(temperature, humidity);
}

void publishQueuedReadings() {
  while (mqttClient.connected() && bufferCount > 0) {
    const SensorReading reading = readingBuffer[bufferHead];

    char payload[160];
    snprintf(payload, sizeof(payload),
             "{\"sequence\":%lu,\"temperature\":%.2f,\"humidity\":%.2f}",
             (unsigned long)reading.sequence,
             reading.temperature,
             reading.humidity);

    // PubSubClient publish() uses QoS 0. A true return means the message
    // was accepted by the client for transmission, not confirmed by the broker.
    if (!mqttClient.publish(MQTT_TOPIC, payload)) {
      Serial.println("MQTT publish failed; keeping reading in queue.");
      break;
    }

    Serial.print("MQTT publish queued: ");
    Serial.println(payload);

    bufferHead = (bufferHead + 1) % BUFFER_CAPACITY;
    bufferCount--;
    mqttClient.loop();
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println();
  Serial.println("ESP32 Wi-Fi MQTT Offline Buffering System");

  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setKeepAlive(30);
  mqttClient.setSocketTimeout(5);

  Serial.println("System initialized.");
}

void loop() {
  maintainWiFi();
  maintainMQTT();

  if (mqttClient.connected()) {
    mqttClient.loop();
  }

  const uint32_t now = millis();
  if (now - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = now;
    collectSensorReading();
  }

  if (mqttClient.connected()) {
    publishQueuedReadings();
  }

  delay(10);
}
