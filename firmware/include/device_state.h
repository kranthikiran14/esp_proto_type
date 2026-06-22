#pragma once

#include <Arduino.h>

namespace DeviceState {
    extern bool wifiConnected;
    extern bool mqttConnected;
    extern uint32_t publishIntervalMs;
    extern String deviceId;

    void init();
    void setLed(bool on);
    void blinkLed(int times, int delayMs = 100);
}
