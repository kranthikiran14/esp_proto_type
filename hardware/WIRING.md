# Wiring guide — prototype breadboard

Use this for first firmware bring-up before assembling the custom PCB.

## ESP32 DevKit + BME280 breakout

```
                    ESP32 DevKit V1
                 ┌─────────────────┐
                 │                 │
    BME280 VCC ──┤ 3V3             │
    BME280 GND ──┤ GND             │
    BME280 SDA ──┤ GPIO21 (D21)    │
    BME280 SCL ──┤ GPIO22 (D22)    │
                 │                 │
                 └─────────────────┘
```

## Pin assignment (firmware)

| Signal | GPIO | Notes |
|--------|------|-------|
| I²C SDA | 21 | 4.7 kΩ pull-up to 3.3 V |
| I²C SCL | 22 | 4.7 kΩ pull-up to 3.3 V |
| Status LED | 2 | Active low on DevKit built-in LED |
| Factory reset | 0 | BOOT button (hold 5 s to clear WiFi) |

## Power budget

| Block | Active | Deep sleep |
|-------|--------|------------|
| ESP32 (WiFi TX) | ~160 mA peak | ~10 µA |
| BME280 | ~338 µA | ~0.1 µA |
| **Total** | **~170 mA peak** | **~15 µA** |

At 3.3 V, active average ~80 mA with 30 s publish interval → ~26 mAh/day. A 2000 mAh cell yields ~75 days (ignoring self-discharge).

## Bring-up checklist

1. Verify 3.3 V rail is 3.25–3.35 V under load
2. Scan I²C bus — BME280 default address `0x76` or `0x77`
3. Flash firmware, confirm serial output at 115200 baud
4. Device joins WiFi and publishes to `envnode/{device_id}/telemetry`

## Common issues

| Symptom | Likely cause | Fix |
|---------|--------------|-----|
| I²C NACK | Wrong address or wiring | Swap SDA/SCL, check 3.3 V |
| WiFi fails | 2.4 GHz only | ESP32 does not support 5 GHz |
| MQTT disconnect | Broker unreachable | Check `MQTT_HOST` in config.h |
