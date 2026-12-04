# ESP32 Wi-Fi MQTT Sensor Monitoring with Offline Data Buffering

## Overview
This project uses an ESP32 and a DHT22 sensor to collect temperature and humidity readings. The readings are published to an MQTT broker over Wi-Fi. If the network is unavailable, readings are temporarily stored in a circular RAM buffer and sent when connectivity returns.

## Features
- Temperature and humidity sensing with DHT22
- Wi-Fi connectivity using ESP32
- MQTT publishing using PubSubClient
- Automatic Wi-Fi reconnection attempts
- Automatic MQTT reconnection attempts
- Offline queue for up to 50 readings
- Buffered readings are published after reconnection

## Hardware / Simulation
- ESP32 DevKit
- DHT22 sensor
- Wokwi simulator or compatible physical hardware

## Pin connections

| DHT22 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA / DATA | GPIO 15 |

## Required libraries
- DHT sensor library (Adafruit)
- Adafruit Unified Sensor
- PubSubClient

For Wokwi, these dependencies are listed in `libraries.txt`.

## Configuration
The example is configured for Wokwi:
- Wi-Fi SSID: `Wokwi-GUEST`
- Wi-Fi password: empty
- MQTT host: `broker.hivemq.com`
- MQTT port: `1883`
- MQTT topic: `esp32/offline/sensor/demo-your-unique-id`

Change the MQTT topic to a unique name before testing, for example `esp32/offline/sensor/team-name-123`.

## How it works
1. The ESP32 reads temperature and humidity every five seconds.
2. Each valid reading is added to the RAM queue.
3. When Wi-Fi and MQTT are connected, queued readings are published.
4. If the network is unavailable, readings remain queued.
5. After reconnection, queued readings are sent in order.

## Testing
1. Start the Wokwi simulation.
2. Open the Serial Monitor and check that readings are collected.
3. Connect an MQTT client to `broker.hivemq.com:1883`.
4. Subscribe to the exact topic configured in `sketch.ino`.
5. Observe incoming JSON messages.
6. Simulate a network outage if supported by your test setup, then restore connectivity and check that queued readings are transmitted.

## Example MQTT payload
```json
{
  "sequence": 1,
  "temperature": 28.00,
  "humidity": 65.00
}
```

## Limitations
- The buffer is stored in RAM. It is cleared if the ESP32 resets or loses power.
- The buffer holds 50 readings. If full, the oldest reading is discarded.
- PubSubClient publishes using MQTT QoS 0. A successful `publish()` call is not an end-to-end broker acknowledgement.
- The public MQTT broker and port 1883 are for demonstration only. Do not send sensitive data.

## Evidence
Add your own screenshots to the `evidence/` folder:
- `circuit.png` — Wokwi circuit
- `serial-monitor.png` — sensor readings
- `mqtt-messages.png` — messages received by MQTT subscriber
- `offline-reconnect.png` — offline buffering and reconnection test

## License
MIT
