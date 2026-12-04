# ESP32-Based-Wi-Fi-MQTT-Sensor-Monitoring-with-Offline-Data-Buffering
An IoT-based sensor monitoring system using ESP32 and DHT22 to collect temperature and humidity data, publish readings through Wi-Fi using MQTT, automatically reconnect during network failures, and temporarily buffer sensor readings while offline for transmission after reconnection.
# ESP32-Based Wi-Fi MQTT Sensor Monitoring with Offline Data Buffering

## 📌 Project Overview

This project is an IoT-based sensor monitoring system developed using an ESP32 microcontroller and a DHT22 temperature and humidity sensor.

The system collects environmental data and transmits the readings to an MQTT broker through Wi-Fi. It is designed to handle unreliable network connections using automatic reconnection and offline data buffering.

When the network is disconnected, sensor readings are temporarily stored in memory and automatically published when the connection is restored.

## 🎯 Objectives

- Monitor temperature and humidity in real time.
- Transmit sensor readings using Wi-Fi and MQTT.
- Implement automatic network reconnection.
- Store sensor readings during network failures.
- Transmit buffered readings after reconnection.

## ✨ Key Features

- ESP32-based IoT monitoring.
- DHT22 temperature and humidity sensing.
- Wireless communication using Wi-Fi.
- MQTT-based data transmission.
- Automatic Wi-Fi reconnection.
- Automatic MQTT reconnection.
- Offline data buffering.
- Automatic transmission of stored readings.

## 🛠️ Hardware Requirements

| Component | Description |
|---|---|
| ESP32 | Main microcontroller |
| DHT22 | Temperature and humidity sensor |
| Breadboard | Circuit connection |
| Jumper Wires | Electrical connections |

## 💻 Software Requirements

- Arduino IDE
- Wokwi Simulator
- Arduino C++
- DHT Sensor Library
- Adafruit Unified Sensor Library
- PubSubClient MQTT Library

## 🔌 Circuit Connections

| DHT22 Sensor | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| DATA | GPIO 15 |

## ⚙️ Working Principle

1. The DHT22 sensor measures temperature and humidity.
2. The ESP32 collects sensor readings every five seconds.
3. The readings are temporarily stored in a buffer.
4. The ESP32 publishes the readings to an MQTT broker through Wi-Fi.
5. If the network connection fails, readings remain stored in the buffer.
6. The ESP32 continuously attempts to reconnect to Wi-Fi and MQTT.
7. Once connectivity is restored, buffered readings are automatically transmitted.

## 📡 Communication Details

- **Microcontroller:** ESP32
- **Communication Protocol:** MQTT
- **Network:** Wi-Fi
- **MQTT Broker:** broker.hivemq.com
- **MQTT Port:** 1883
- **Sensor:** DHT22
- **Data Format:** JSON

## 📊 Sample Output

```json
{
  "sequence": 1,
  "temperature": 28.00,
  "humidity": 65.00
}
```

## 📂 Project Structure

```text
ESP32-WiFi-MQTT-Offline-Data-Buffering/
│
├── sketch.ino
├── diagram.json
├── libraries.txt
├── README.md
├── LICENSE
├── .gitignore
│
└── evidence/
    ├── circuit.png
    ├── serial-monitor.png
    ├── mqtt-messages.png
    └── offline-reconnect.png
```

## 🧪 Testing and Validation

The project can be tested using the Wokwi simulator and an MQTT client.

Testing includes:

- Verifying temperature and humidity readings.
- Checking MQTT message transmission.
- Testing network disconnection.
- Verifying offline data buffering.
- Checking automatic reconnection.
- Confirming transmission of buffered readings.

## 🌍 Applications

- Smart agriculture.
- Industrial monitoring.
- Environmental monitoring.
- Remote temperature monitoring.
- IoT-based data acquisition systems.

## ⚠️ Limitations

- Buffered readings are stored in RAM and are lost after a restart or power failure.
- The buffer can store up to 50 readings.
- If the buffer becomes full, the oldest reading is discarded.
- MQTT QoS 0 does not provide broker delivery confirmation.
- The public MQTT broker is intended for demonstration purposes.

## 🚀 Future Enhancements

- Cloud-based data storage.
- Real-time monitoring dashboard.
- Permanent offline storage using SD card.
- Mobile application integration.
- Secure MQTT communication.

## 👨‍💻 Author

**ESP32 IoT Project**

## 📜 License

This project is licensed under the MIT License.

---

**Project Status:** Development and Testing

**Project Category:** Internet of Things (IoT)
