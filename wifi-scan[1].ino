 
/*
  Project Name : ESP32 WiFi MQTT Offline Data Buffering
  Board        : ESP32 DevKit V1
  Sensor       : DHT22
  Communication: WiFi + MQTT
  Description  : Collects sensor readings, publishes them
                 through MQTT, and buffers readings offline.
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// ---------------- WiFi Configuration ----------------

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char* MQTT_TOPIC = "esp32/offline/sensor";

// ---------------- Sensor Configuration ----------------

#define DHT_PIN 15
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// ---------------- Network Clients ----------------

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

// ---------------- Buffer Configuration ----------------

const int BUFFER_SIZE = 50;

struct SensorReading {
  float temperature;
  float humidity;
};

SensorReading readingBuffer[BUFFER_SIZE];

int bufferHead = 0;
int bufferTail = 0;
int bufferCount = 0;

// ---------------- Timing Configuration ----------------

const unsigned long SENSOR_INTERVAL = 5000;
const unsigned long WIFI_RETRY_INTERVAL = 5000;
const unsigned long MQTT_RETRY_INTERVAL = 5000;

unsigned long lastSensorRead = 0;
unsigned long lastWiFiAttempt = 0;
unsigned long lastMQTTAttempt = 0;

// ---------------- Buffer Functions ----------------

void storeReading(float temperature, float humidity) {

  if (bufferCount >= BUFFER_SIZE) {
    Serial.println("WARNING: Buffer full. Oldest reading discarded.");

    bufferHead = (bufferHead + 1) % BUFFER_SIZE;
    bufferCount--;
  }

  readingBuffer[bufferTail].temperature = temperature;
  readingBuffer[bufferTail].humidity = humidity;

  bufferTail = (bufferTail + 1) % BUFFER_SIZE;
  bufferCount++;

  Serial.print("Reading stored. Buffer size: ");
  Serial.println(bufferCount);
}

// ---------------- WiFi Connection ----------------

void maintainWiFiConnection() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  unsigned long currentTime = millis();

  if (currentTime - lastWiFiAttempt >= WIFI_RETRY_INTERVAL) {

    lastWiFiAttempt = currentTime;

    Serial.println("WiFi disconnected. Reconnecting...");

    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }
}

// ---------------- MQTT Connection ----------------

void maintainMQTTConnection() {

  if (WiFi.status() != WL_CONNECTED || mqttClient.connected()) {
    return;
  }

  unsigned long currentTime = millis();

  if (currentTime - lastMQTTAttempt >= MQTT_RETRY_INTERVAL) {

    lastMQTTAttempt = currentTime;

    Serial.println("Connecting to MQTT broker...");

    String clientID = "ESP32-Sensor-" +
                      String((uint32_t)ESP.getEfuseMac(), HEX);

    if (mqttClient.connect(clientID.c_str())) {

      Serial.println("MQTT connected successfully!");

    } else {

      Serial.print("MQTT connection failed. State: ");
      Serial.println(mqttClient.state());
    }
  }
}

// ---------------- Sensor Reading ----------------

void readSensorData() {

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {

    Serial.println("ERROR: Failed to read sensor!");
    return;
  }

  Serial.println("---------------------------");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  storeReading(temperature, humidity);
}

// ---------------- MQTT Data Publishing ----------------

void publishBufferedReadings() {

  if (!mqttClient.connected()) {
    return;
  }

  while (bufferCount > 0 && mqttClient.connected()) {

    SensorReading reading = readingBuffer[bufferHead];

    char payload[128];

    snprintf(
      payload,
      sizeof(payload),
      "{\"temperature\":%.2f,\"humidity\":%.2f}",
      reading.temperature,
      reading.humidity
    );

    bool published = mqttClient.publish(
      MQTT_TOPIC,
      payload,
      false
    );

    if (published) {

      Serial.print("MQTT DATA SENT: ");
      Serial.println(payload);

      bufferHead = (bufferHead + 1) % BUFFER_SIZE;
      bufferCount--;

    } else {

      Serial.println("Publishing failed. Reading retained.");
      break;
    }

    mqttClient.loop();
  }
}

// ---------------- Setup ----------------

void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("================================");
  Serial.println(" ESP32 IoT SENSOR MONITORING");
  Serial.println(" Offline Data Buffering System");
  Serial.println("================================");

  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setBufferSize(256);

  Serial.println("System initialized.");
}

// ---------------- Main Loop ----------------

void loop() {

  unsigned long currentTime = millis();

  // Maintain WiFi connection
  maintainWiFiConnection();

  // Maintain MQTT connection
  maintainMQTTConnection();

  // Process MQTT connection
  if (mqttClient.connected()) {
    mqttClient.loop();
  }

  // Read sensor at regular intervals
  if (currentTime - lastSensorRead >= SENSOR_INTERVAL) {

    lastSensorRead = currentTime;

    readSensorData();
  }

  // Publish buffered readings when online
  if (mqttClient.connected() && bufferCount > 0) {

    publishBufferedReadings();
  }

  delay(10);
}

