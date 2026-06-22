# System architecture

## Overview

EnvNode follows a three-tier IoT architecture common in connected product development:

```
┌──────────────┐     WiFi/MQTT      ┌──────────────┐     HTTP/SSE     ┌──────────────┐
│   Device     │ ─────────────────► │   Backend    │ ───────────────► │  Web client  │
│  (ESP32)     │   telemetry JSON   │  (Node.js)   │   REST + events  │  (browser)   │
└──────────────┘                    └──────────────┘                  └──────────────┘
       │                                   │
       │ OTA (HTTP)                        │ SQLite
       └───────────────────────────────────┘
```

## Device firmware architecture

```
main.cpp
  ├── WiFiManager      — connect, reconnect, captive-portal fallback
  ├── SensorManager    — BME280 driver, calibration, AQI estimate
  ├── MqttClient       — publish telemetry, subscribe to commands
  ├── OtaManager       — HTTP OTA firmware updates
  └── DeviceState      — shared state, watchdog, metrics
```

### Task model (FreeRTOS via Arduino)

| Task | Priority | Period | Responsibility |
|------|----------|--------|----------------|
| `sensorTask` | 2 | 5 s | Read BME280, filter readings |
| `mqttTask` | 3 | 30 s | Publish telemetry batch |
| `wifiTask` | 4 | 1 s | Monitor link, reconnect |
| `loop()` | 1 | — | OTA handler, button, watchdog feed |

### Reliability features

- **Watchdog timer:** 30 s timeout, fed on successful MQTT publish
- **Exponential backoff:** WiFi/MQTT reconnect (1 s → 60 s cap)
- **Last-will MQTT:** broker publishes offline status on disconnect
- **NVS config:** WiFi credentials and device ID persist across reboot

## Backend architecture

```
server/src/
  index.js       — Express app, routes, SSE hub
  mqtt.js        — Subscribe to envnode/+/telemetry, parse JSON
  db.js          — SQLite schema, insert + query helpers
  public/        — Static dashboard (Chart.js, EventSource)
```

### Data flow

1. Device publishes to `envnode/{device_id}/telemetry`
2. `mqtt.js` validates payload, inserts row into `readings` table
3. `index.js` broadcasts SSE event to connected browsers
4. Dashboard appends point to live chart and updates gauges

## Security model (prototype)

| Concern | Prototype | Production recommendation |
|---------|-----------|---------------------------|
| MQTT auth | Open broker on LAN | TLS + username/password or certs |
| OTA | Unsigned HTTP | HTTPS + signed firmware (esp_secure_boot) |
| API | No auth on localhost | JWT + device registration |
| WiFi | PSK in NVS | WPA3, optional BLE provisioning |

## Scalability path

| Scale | Change |
|-------|--------|
| 1–10 devices | Current stack (SQLite, single Node process) |
| 10–1000 | PostgreSQL + TimescaleDB, Redis pub/sub for SSE |
| 1000+ | AWS IoT Core / GCP IoT, device shadows, fleet OTA |

## OTA update flow

```
1. Operator uploads firmware.bin to server POST /api/ota
2. Server exposes GET /api/ota/latest.bin
3. Device checks version on boot; if newer, downloads via HTTPUpdate
4. Device reboots into new partition (ESP32 dual-OTA partition table)
```

## Deep sleep mode (battery variant)

Documented in firmware — device wakes every `SLEEP_INTERVAL_SEC`, samples, publishes, sleeps. Estimated 75-day battery life on 18650 (see hardware/WIRING.md power budget).
