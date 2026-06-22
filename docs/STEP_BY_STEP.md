# Step-by-step testing guide

Test each step before moving to the next. You only need an **ESP32 DevKit** — no sensor required.

---

## What you need

| Item | Notes |
|------|-------|
| ESP32 DevKit | Any ESP32-WROOM board with USB |
| PC (Linux) | Same WiFi network as ESP32 |
| Docker | For MQTT broker (or install Mosquitto locally) |
| Node.js 18+ | For the receiver page |
| PlatformIO | VS Code / Cursor extension, or `pip install platformio` |

---

## Step 0 — Find your PC IP address

The ESP32 needs your computer's IP to send MQTT data.

```bash
hostname -I | awk '{print $1}'
```

Example: `192.168.1.105` — write this down.

---

## Step 1 — Start MQTT broker + receiver (on PC)

Open **terminal 1**:

```bash
cd /home/kranthi/Pictures/prototype_project/esp_proto_type
docker compose up -d
```

### Option A — Receiver web page (recommended)

Open **terminal 2**:

```bash
cd /home/kranthi/Pictures/prototype_project/esp_proto_type/server
npm install
npm start
```

Open http://localhost:3000 — you should see "Waiting for ESP32..."

> No npm? Install with `sudo apt install npm` or use **Option B** below.

### Option B — Terminal only (no npm needed)

```bash
chmod +x scripts/mqtt_listen.sh
./scripts/mqtt_listen.sh
```

Messages print in the terminal when ESP32 sends data.

**Verify Step 1:**
- Option A: browser shows waiting page; terminal shows `[mqtt] Connected`
- Option B: script says "Listening on envnode/+/telemetry"

---

## Step 2 — Flash firmware to ESP32

```bash
cd /home/kranthi/Pictures/prototype_project/esp_proto_type/firmware
pio run -t upload
pio device monitor
```

**Verify Step 2:**
- Serial shows `EnvNode — ESP32 Simulated Sensor`
- Device ID printed, e.g. `envnode-A4CF12`

---

## Step 3 — WiFi setup (dynamic credentials)

On **first boot**, ESP32 creates a WiFi hotspot:

| Field | Value |
|-------|-------|
| Network name | `EnvNode-Setup` |
| Password | `envnode1234` |

**On your phone or laptop:**

1. Connect to `EnvNode-Setup`
2. Captive portal opens (or go to http://192.168.4.1)
3. Select your home WiFi SSID
4. Enter WiFi password
5. Enter **MQTT broker IP** = your PC IP from Step 0 (e.g. `192.168.1.105`)
6. Save

**Verify Step 3** (serial monitor):

```
[WiFi] Connected — IP: 192.168.1.xxx
[WiFi] MQTT broker: 192.168.1.105
```

**To change WiFi later:**
- Hold **BOOT** button for 3 seconds → ESP32 resets and clears saved WiFi
- Or type `wifi setup` in serial monitor

---

## Step 4 — MQTT connection

After WiFi connects, firmware automatically tries MQTT.

**Verify Step 4** (serial monitor):

```
[MQTT] Step 3 — connecting to 192.168.1.105:1883 ...
[MQTT] Connected — ready to publish sensor data
```

Built-in LED stays **on** when both WiFi and MQTT are connected.

**If MQTT fails:**
- Check `docker compose ps` — Mosquitto must be running
- Confirm PC IP is correct in the portal
- PC firewall may block port 1883 — allow it or disable firewall for testing

---

## Step 5 — Confirm data on receiver page

Every **10 seconds** the ESP32 publishes simulated sensor data.

**Verify Step 5** (serial monitor):

```
[SimSensor] temp=22.1°C  humidity=45%  mode=normal
[Step 5] Sending data to portal...
[MQTT] Published: {"device_id":"envnode-...","temp_c":22.1,...}
```

**Verify Step 5** (browser http://localhost:3000):
- New message card appears with temperature, device ID, JSON payload
- Page updates live without refresh

---

## Step 6 — Test high / low temperature simulation

In the **serial monitor**, type these commands one at a time:

| Command | Simulated temp | Use case |
|---------|----------------|----------|
| `mode normal` | ~22°C | Normal room |
| `mode high` | ~45°C | Heat alert test |
| `mode low` | ~5°C | Cold alert test |
| `mode alt` | switches every 30s | Auto high/low test |

**Verify Step 6:**
- Serial shows new temp values
- Receiver page shows red border for high temp, blue for low temp
- JSON includes `"sim_mode": "high_temp"` etc.

---

## Quick checklist

```
[ ] Step 0 — PC IP noted
[ ] Step 1 — docker + npm start running, localhost:3000 loads
[ ] Step 2 — firmware flashed, serial monitor open
[ ] Step 3 — WiFi portal configured, ESP32 has IP
[ ] Step 4 — MQTT connected in serial log
[ ] Step 5 — data appears on localhost:3000
[ ] Step 6 — mode high / mode low changes temp on portal
```

---

## Troubleshooting

| Problem | Fix |
|---------|-----|
| Portal doesn't open | Connect manually to `EnvNode-Setup`, browse to `192.168.4.1` |
| WiFi connects but no MQTT | Wrong broker IP — hold BOOT 3s, re-enter PC IP |
| Server shows no data | Check topic in server log; ESP must use same WiFi as PC |
| `pio` not found | Install PlatformIO: `pip install platformio` |
| Docker not running | `sudo systemctl start docker` or install Mosquitto natively |

---

## Serial commands reference

```
help          — list commands
mode normal   — ~22°C
mode high     — ~45°C
mode low      — ~5°C
mode alt      — alternate high/low
wifi setup    — reopen config portal
```
