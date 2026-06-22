# Bill of Materials — EnvNode Rev A

Prototype build using off-the-shelf modules. Custom PCB design documented in [SCHEMATIC.md](SCHEMATIC.md) for production.

## Core components

| Ref | Qty | Part | Description | Supplier | Unit cost (USD) |
|-----|-----|------|-------------|----------|-----------------|
| U1 | 1 | ESP32-WROOM-32E | Dual-core MCU, WiFi/BLE, 4 MB flash | Espressif / DevKit | ~$5 |
| U2 | 1 | BME280 | Temp / RH / pressure, I²C | Bosch / Adafruit #2652 | ~$10 |
| U3 | 1 | AMS1117-3.3 | 3.3 V LDO regulator (800 mA) | AMS | ~$0.15 |
| C1–C4 | 4 | 100 nF | Decoupling, X7R, 0603 | Generic | ~$0.02 ea |
| C5 | 1 | 10 µF | Bulk cap on 3.3 V rail, 0805 | Generic | ~$0.05 |
| C6 | 1 | 22 µF | LDO input bulk, 0805 | Generic | ~$0.08 |
| R1, R2 | 2 | 4.7 kΩ | I²C pull-ups, 0603 | Generic | ~$0.01 ea |
| D1 | 1 | SS34 | Reverse polarity protection (Schottky) | Generic | ~$0.10 |
| J1 | 1 | USB-C receptacle | 5 V power input | Generic | ~$0.30 |
| J2 | 1 | 2×5 header | BME280 module socket (optional) | — | ~$0.20 |

## Prototype shortcut (recommended for first bring-up)

| Item | Notes |
|------|-------|
| ESP32 DevKit V1 | Built-in USB-UART, 3.3 V regulator, boot/reset |
| BME280 breakout | Pre-populated module with level shifters |
| Jumper wires | Breadboard or perfboard assembly |

**Prototype BOM cost: ~$15–20**

## Production PCB additions (Rev B)

| Ref | Part | Purpose |
|-----|------|---------|
| U4 | CP2102N | USB-UART for factory flash |
| SW1 | Tactile switch | BOOT / factory reset |
| LED1 | Green 0603 | Status (WiFi connected) |
| LED2 | Blue 0603 | MQTT publishing |
| Q1 | AO3400 N-MOS | Deep-sleep power gate for sensor rail |
| BAT1 | Holder + 18650 | Battery backup option |

## Enclosure

| Option | Material | Notes |
|--------|----------|-------|
| Proto | 3D printed ABS | Vent slots for airflow, wall-mount tabs |
| Prod | Injection molded ABS/PC | IP54 vents, UL94-V0 |

## Tools required

- Soldering iron (fine tip for 0603)
- USB serial cable (CP2102 or built-in DevKit)
- Multimeter for power rail verification
- Logic analyzer (optional, for I²C debug)
