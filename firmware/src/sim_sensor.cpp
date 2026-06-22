#include "sim_sensor.h"
#include <math.h>

static SimMode currentMode = SimMode::NORMAL;
static uint32_t alternateStartMs = 0;

namespace SimSensor {

    const char* modeName(SimMode mode) {
        switch (mode) {
            case SimMode::HIGH_TEMP:   return "high_temp";
            case SimMode::LOW_TEMP:    return "low_temp";
            case SimMode::ALTERNATING: return "alternating";
            default:                   return "normal";
        }
    }

    bool begin() {
        alternateStartMs = millis();
        Serial.println("[SimSensor] Simulated sensor ready (no hardware needed)");
        Serial.println("[SimSensor] Type 'help' for mode commands");
        return true;
    }

    void setMode(SimMode mode) {
        currentMode = mode;
        alternateStartMs = millis();
        Serial.printf("[SimSensor] Mode -> %s\n", modeName(mode));
    }

    SimMode getMode() {
        return currentMode;
    }

    static SimMode effectiveMode() {
        if (currentMode != SimMode::ALTERNATING) return currentMode;
        bool highPhase = ((millis() - alternateStartMs) / 30000) % 2 == 0;
        return highPhase ? SimMode::HIGH_TEMP : SimMode::LOW_TEMP;
    }

    SensorReading read() {
        SensorReading r;
        SimMode active = effectiveMode();
        float t = millis() / 1000.0f;

        switch (active) {
            case SimMode::HIGH_TEMP:
                r.tempC = 45.0f + sinf(t * 0.1f) * 1.5f;
                r.humidityPct = 25.0f + sinf(t * 0.05f) * 3.0f;
                break;
            case SimMode::LOW_TEMP:
                r.tempC = 5.0f + sinf(t * 0.1f) * 1.0f;
                r.humidityPct = 80.0f + sinf(t * 0.05f) * 5.0f;
                break;
            default:
                r.tempC = 22.0f + sinf(t * 0.08f) * 2.0f;
                r.humidityPct = 45.0f + cosf(t * 0.06f) * 8.0f;
                break;
        }

        r.modeLabel = modeName(currentMode);
        r.valid = true;
        return r;
    }

    void processCommand(const String& rawCmd) {
        String cmd = rawCmd;
        cmd.trim();
        cmd.toLowerCase();

        if (cmd == "mode normal" || cmd == "normal") setMode(SimMode::NORMAL);
        else if (cmd == "mode high" || cmd == "high") setMode(SimMode::HIGH_TEMP);
        else if (cmd == "mode low" || cmd == "low") setMode(SimMode::LOW_TEMP);
        else if (cmd == "mode alt" || cmd == "alt") setMode(SimMode::ALTERNATING);
        else if (cmd == "help") {
            Serial.println("Commands:");
            Serial.println("  mode normal  - ~22°C");
            Serial.println("  mode high    - ~45°C (heat alert test)");
            Serial.println("  mode low     - ~5°C  (cold alert test)");
            Serial.println("  mode alt     - switch high/low every 30s");
            Serial.println("  wifi setup   - reopen WiFi + MQTT config portal");
        } else if (cmd.length() > 0) {
            Serial.printf("[SimSensor] Unknown: '%s' — type 'help'\n", cmd.c_str());
        }
    }

    void handleSerialCommand() {
        if (!Serial.available()) return;
        processCommand(Serial.readStringUntil('\n'));
    }
}
