# EnvNode — ESP32 Simulated Sensor Prototype

ESP32-only prototype: **no physical sensor needed**. Simulates temperature (normal / high / low), connects to WiFi via a setup portal, sends MQTT data to a minimal receiver page.

## Quick start

Full instructions: **[docs/STEP_BY_STEP.md](docs/STEP_BY_STEP.md)**

```bash
# Terminal 1 — MQTT broker
docker compose up -d

# Terminal 2 — receiver page
cd server && npm install && npm start
# Open http://localhost:3000

# Terminal 3 — flash ESP32
cd firmware && pio run -t upload && pio device monitor
```

Then connect to WiFi AP **`EnvNode-Setup`** (password: `envnode1234`) and enter your home WiFi + PC IP.

## Project layout

```
firmware/     ESP32 code — simulated sensor + WiFi portal + MQTT
server/       Minimal receiver — proves data arrives from ESP32
docs/         Step-by-step testing guide
hardware/     Reference docs (for when you add a real sensor later)
```

## Simulated sensor modes

| Serial command | Temperature |
|----------------|-------------|
| `mode normal` | ~22°C |
| `mode high` | ~45°C |
| `mode low` | ~5°C |
| `mode alt` | Switches high/low every 30s |

## WiFi setup

- **First boot:** captive portal on AP `EnvNode-Setup`
- **Change credentials:** hold BOOT 3 seconds, or type `wifi setup` in serial monitor
- **MQTT broker IP:** entered in the same portal (your PC's IP)

## License

MIT
