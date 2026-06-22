# Circuit design — EnvNode Rev A

## Block diagram

```mermaid
flowchart LR
    USB["USB-C 5V"] --> D1["Reverse protection"]
    D1 --> LDO["AMS1117-3.3"]
    LDO --> ESP["ESP32-WROOM-32"]
    LDO --> BME["BME280 sensor"]
    ESP <-->|I2C| BME
    ESP --> ANT["WiFi antenna"]
    ESP --> MQTT["MQTT broker"]
    MQTT --> SRV["Node.js server"]
    SRV --> WEB["Web dashboard"]
```

## Power supply

```
USB-C VBUS (5V)
    │
    ├── D1 SS34 (cathode to load) ── reverse polarity protection
    │
    ├── C6 22µF ── input bulk
    │
    └── U3 AMS1117-3.3
            │
            ├── C5 10µF + C1 100nF ── output bulk / HF decoupling
            │
            └── 3.3V rail
                    ├── ESP32 VDD (multiple 100nF at each power pin)
                    └── BME280 VCC
```

**Design notes:**

- SS34 Schottky drops ~0.3 V; LDO input sees 4.5–4.7 V from USB — sufficient for 3.3 V regulation
- AMS1117 dropout ~1.1 V at 500 mA; not suitable for battery below ~4.0 V — Rev B adds TPS63001 buck-boost
- Each ESP32 power pin gets a dedicated 100 nF cap placed within 2 mm

## I²C sensor interface

```
3.3V ──┬── R1 4.7k ──┬── SDA (GPIO21) ── BME280 SDA
       │             │
       └── R2 4.7k ──┴── SCL (GPIO22) ── BME280 SCL

BME280 GND ── AGND plane
BME280 VCC ── 3.3V (local 100nF C2)
```

**Design notes:**

- Pull-ups sized for 100 kHz I²C at ~3 m cable length on prototype harness
- Keep I²C traces away from ESP32 antenna keep-out zone (see ESP32-WROOM-32 datasheet § PCB layout)
- Optional ESD: USBLC6-2SC6 on SDA/SCL for field deployment

## ESP32 minimum system

```
ESP32-WROOM-32
  ├── EN ── 10k pull-up + 1µF to GND (reset timing)
  ├── GPIO0 ── 10k pull-up (boot from flash)
  ├── GPIO2 ── Status LED + 330Ω to GND
  └── Decoupling: 100nF × 4 on module power pins
```

## Antenna / RF

- DevKit: PCB antenna on module — no external layout required
- Custom PCB: copy Espressif reference keep-out — no copper or components under antenna area
- Target TX power: +15 dBm (802.11b) for indoor range ~30 m through one wall

## Status indicators

| LED | GPIO | State |
|-----|------|-------|
| Green | 2 | Solid = WiFi connected; blink = MQTT publish |
| Blue | 4 | Fast blink = provisioning mode |

## Test points

| TP | Signal | Use |
|----|--------|-----|
| TP1 | 3.3V | Rail check |
| TP2 | GND | Reference |
| TP3 | SDA | I²C debug |
| TP4 | TX0 | Serial log (GPIO1) |

## PCB stack (production target)

| Layer | Content |
|-------|---------|
| Top | Components, RF keep-out |
| Inner 1 | GND pour |
| Inner 2 | 3.3 V pour |
| Bottom | Short signal routes, test points |

**Board size:** 45 mm × 35 mm (fits off-the-shelf ABS enclosure)

## Revision history

| Rev | Date | Changes |
|-----|------|---------|
| A | 2026-06 | Initial prototype — DevKit + module |
| B | planned | Custom PCB, USB-C, battery, SGP30 VOC sensor |
