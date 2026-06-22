#pragma once

#include <Arduino.h>

enum class SimMode : uint8_t {
    NORMAL = 0,   // ~22°C comfortable
    HIGH_TEMP,    // ~45°C heat alert
    LOW_TEMP,     // ~5°C cold alert
    ALTERNATING   // switches high/low every 30s
};

struct SensorReading {
    float tempC = 0;
    float humidityPct = 0;
    const char* modeLabel = "normal";
    bool valid = false;
};

namespace SimSensor {
    bool begin();
    SensorReading read();
    void setMode(SimMode mode);
    SimMode getMode();
    const char* modeName(SimMode mode);
    void processCommand(const String& cmd);
    void handleSerialCommand();
}
