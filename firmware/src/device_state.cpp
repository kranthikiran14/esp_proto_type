#include "device_state.h"
#include "config.h"
#include <WiFi.h>

namespace DeviceState {
    bool wifiConnected = false;
    bool mqttConnected = false;
    uint32_t publishIntervalMs = PUBLISH_INTERVAL_MS;
    String deviceId;

    void init() {
        pinMode(STATUS_LED, OUTPUT);
        digitalWrite(STATUS_LED, HIGH);
        uint8_t mac[6];
        WiFi.macAddress(mac);
        char suffix[7];
        snprintf(suffix, sizeof(suffix), "%02X%02X%02X", mac[3], mac[4], mac[5]);
        deviceId = String("envnode-") + suffix;
        Serial.printf("[Device] ID: %s\n", deviceId.c_str());
    }

    void setLed(bool on) {
        digitalWrite(STATUS_LED, on ? LOW : HIGH);
    }

    void blinkLed(int times, int delayMs) {
        for (int i = 0; i < times; i++) {
            setLed(true);
            delay(delayMs);
            setLed(false);
            delay(delayMs);
        }
    }
}
