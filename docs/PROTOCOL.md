# MQTT protocol specification

## Topic hierarchy

```
envnode/
  {device_id}/
    telemetry          device → cloud (JSON, retained: false)
    status             device → cloud (online/offline, LWT)
    command            cloud → device (JSON commands)
```

`device_id` format: `envnode-` + last 6 hex chars of ESP32 MAC (e.g. `envnode-A4CF12`).

## Telemetry payload

Published every **30 seconds** (configurable via `PUBLISH_INTERVAL_MS`).

```json
{
  "device_id": "envnode-A4CF12",
  "fw_version": "1.0.0",
  "uptime_s": 3600,
  "rssi": -62,
  "temp_c": 23.45,
  "humidity_pct": 48.2,
  "pressure_hpa": 1013.25,
  "aqi": 42,
  "battery_mv": 0
}
```

| Field | Type | Unit | Description |
|-------|------|------|-------------|
| `device_id` | string | — | Unique device identifier |
| `fw_version` | string | — | Semantic version |
| `uptime_s` | uint32 | seconds | Time since boot |
| `rssi` | int8 | dBm | WiFi signal strength |
| `temp_c` | float | °C | Temperature |
| `humidity_pct` | float | % RH | Relative humidity |
| `pressure_hpa` | float | hPa | Barometric pressure |
| `aqi` | uint16 | 0–500 | Estimated air quality index |
| `battery_mv` | uint16 | mV | 0 if USB powered |

### AQI estimation

Prototype uses a simplified indoor AQI derived from humidity and temperature deviation from comfort zone (22 °C, 45% RH). Production would use SGP30 eCO₂/VOC or PMS5003 particulate sensor.

## Status (Last Will and Testament)

**Topic:** `envnode/{device_id}/status`

**LWT payload (on disconnect):**
```json
{"online": false}
```

**On connect:**
```json
{"online": true, "fw_version": "1.0.0"}
```

QoS: **1** for status and telemetry.

## Commands (cloud → device)

**Topic:** `envnode/{device_id}/command`

```json
{"action": "reboot"}
```

```json
{"action": "set_interval", "interval_s": 60}
```

```json
{"action": "ota", "url": "http://192.168.1.10:3000/api/ota/latest.bin"}
```

| Action | Params | Effect |
|--------|--------|--------|
| `reboot` | — | Immediate `ESP.restart()` |
| `set_interval` | `interval_s` | Change publish interval (min 10) |
| `ota` | `url` | Trigger HTTP firmware download |

## REST API (server)

| Method | Path | Description |
|--------|------|-------------|
| GET | `/api/devices` | List known devices |
| GET | `/api/devices/:id/readings?hours=24` | Historical readings |
| GET | `/api/devices/:id/latest` | Most recent reading |
| GET | `/api/events` | SSE stream of new readings |
| POST | `/api/ota` | Upload firmware binary (multipart) |
| GET | `/api/ota/latest.bin` | Download latest firmware |

## Error handling

- Malformed JSON on telemetry → logged, discarded
- Missing required fields → logged with device_id if present
- Duplicate timestamps → allowed (SQLite stores all rows)
