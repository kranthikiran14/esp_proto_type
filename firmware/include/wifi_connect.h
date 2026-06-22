#pragma once

#include <Arduino.h>

namespace WifiConnect {
    bool begin();
    bool isConnected();
    int8_t rssi();
    void loop();
    void startConfigPortal();
    const char* mqttHost();
}
