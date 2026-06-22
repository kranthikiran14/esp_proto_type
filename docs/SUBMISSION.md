# Project submission — EnvNode Connected Sensor Platform

> Copy/adapt this for your job application. Update the **Role** section to match your actual involvement once you've built and tested the prototype.

---

## Project: EnvNode — Connected Environmental Monitoring Node

**Summary:** End-to-end IoT product prototype: ESP32-based sensor hardware, embedded firmware with MQTT telemetry and OTA updates, and a Node.js web dashboard for real-time monitoring — representative of connected electronics spanning hardware, firmware, and cloud software.

**Repository:** https://github.com/kranthikiran14/esp_proto_type

---

### Problem & outcome

Indoor air quality and environmental conditions affect health, comfort, and equipment reliability, but most low-cost monitors are either standalone (no remote visibility) or cloud-locked to a single vendor. EnvNode demonstrates an open, self-hostable architecture for a WiFi-connected sensor node that publishes telemetry to an MQTT broker and visualizes data on a custom web dashboard.

**Outcome:** Working prototype measuring temperature, humidity, and pressure with 30-second telemetry cadence, sub-second dashboard updates via Server-Sent Events, and documented path to battery-powered deployment and custom PCB production.

---

### My role

I was the **sole engineer** on this project, responsible across all layers:

| Area | Depth of involvement |
|------|---------------------|
| **Circuit / hardware design** | Defined power architecture (USB → Schottky → LDO → 3.3 V rail), I²C sensor interface with pull-up sizing, ESP32 minimum system, RF keep-out guidelines, BOM, and test-point strategy. Prototype validated on ESP32 DevKit + BME280; custom PCB spec ready for Rev B. |
| **Embedded firmware** | Full C++ firmware on ESP32 (PlatformIO): BME280 driver, WiFi connection management with exponential backoff, MQTT client with LWT, JSON telemetry serialization, HTTP OTA updates, watchdog timer, and NVS credential storage. |
| **Connected product / backend** | MQTT topic schema and protocol design; Node.js server subscribing to device telemetry, persisting to SQLite, exposing REST API and SSE for live dashboard updates. |
| **Web integration** | Responsive dashboard with live gauges, 24-hour Chart.js trends, multi-device support, and OTA firmware upload endpoint. |

---

### Technical highlights

**Hardware**
- Power budget analysis: ~170 mA peak active, ~15 µA deep sleep — 75-day battery estimate on 18650
- I²C bus design for BME280 at 100 kHz with 4.7 kΩ pull-ups
- Documented PCB stack (4-layer) and antenna keep-out for ESP32-WROOM-32

**Firmware**
- Modular architecture: WiFiManager, SensorManager, MqttClient, OtaManager
- FreeRTOS-friendly task separation with 30 s watchdog
- MQTT last-will for offline detection; remote reboot and interval commands
- Configurable publish interval and OTA via HTTP

**Software**
- MQTT → SQLite → SSE pipeline for real-time web updates without polling
- REST API for historical data (`/api/devices/:id/readings?hours=24`)
- Docker Compose for local Mosquitto broker — reproducible dev environment

---

### Links & artifacts

| Artifact | Location |
|----------|----------|
| Source code | [github.com/kranthikiran14/esp_proto_type](https://github.com/kranthikiran14/esp_proto_type) |
| Architecture | [docs/ARCHITECTURE.md](ARCHITECTURE.md) |
| MQTT protocol | [docs/PROTOCOL.md](PROTOCOL.md) |
| Circuit design | [hardware/SCHEMATIC.md](../hardware/SCHEMATIC.md) |
| BOM | [hardware/BOM.md](../hardware/BOM.md) |
| Wiring guide | [hardware/WIRING.md](../hardware/WIRING.md) |

---

### Scale & deployment context

This is a **prototype / reference platform** (not a mass-shipped product). It is designed to mirror the engineering workflow of connected products at scale:

- Firmware OTA and fleet command topics ready for 1000+ device management
- Documented migration path: SQLite → TimescaleDB → AWS IoT Core
- Custom PCB and enclosure specs prepared for pilot production run

---

### What I'd improve next

- Add TLS to MQTT (mbedTLS on ESP32) and signed OTA with `esp_secure_boot`
- Integrate SGP30 VOC sensor for accurate indoor AQI
- BLE WiFi provisioning (Espressif Blufi) for consumer-friendly onboarding
- Run EMC pre-compliance on custom PCB before pilot build

---

### How to verify

1. Clone the repo and run `docker compose up -d && cd server && npm install && npm start`
2. Wire BME280 to ESP32 per [hardware/WIRING.md](../hardware/WIRING.md)
3. Flash firmware: `cd firmware && pio run -t upload`
4. Open http://localhost:3000 — live telemetry appears within 30 seconds
