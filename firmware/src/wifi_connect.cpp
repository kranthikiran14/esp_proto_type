#include "wifi_connect.h"
#include "device_state.h"
#include "config.h"
#include <WiFi.h>
#include <WiFiManager.h>
#include <lwip/dns.h>

static char mqttHostBuf[40] = MQTT_HOST_DEFAULT;
static WiFiManager wm;

namespace WifiConnect {

    const char* mqttHost() {
        return mqttHostBuf;
    }

    static void applyPublicDns() {
        ip_addr_t dns;
        IP_ADDR4(&dns, 8, 8, 8, 8);
        dns_setserver(0, &dns);
        IP_ADDR4(&dns, 1, 1, 1, 1);
        dns_setserver(1, &dns);
        Serial.println("[WiFi] DNS set to 8.8.8.8 / 1.1.1.1");
    }

    void startConfigPortal() {
        Serial.println("[WiFi] Opening setup portal...");
        Serial.println("[WiFi] 1. Connect phone/laptop to AP: EnvNode-Setup");
        Serial.println("[WiFi] 2. Browser opens automatically — enter your WiFi + MQTT broker IP");

        WiFiManagerParameter mqttParam(
            "mqtt_host", "MQTT broker (IP or hostname)", mqttHostBuf, sizeof(mqttHostBuf));

        wm.addParameter(&mqttParam);
        wm.setConfigPortalBlocking(true);
        wm.setConnectTimeout(30);
        wm.setCaptivePortalEnable(true);

        bool ok = wm.startConfigPortal("EnvNode-Setup", "envnode1234");
        if (ok) {
            strncpy(mqttHostBuf, mqttParam.getValue(), sizeof(mqttHostBuf) - 1);
            mqttHostBuf[sizeof(mqttHostBuf) - 1] = '\0';
            applyPublicDns();
            DeviceState::wifiConnected = true;
            Serial.printf("[WiFi] Connected — IP: %s\n", WiFi.localIP().toString().c_str());
            Serial.printf("[WiFi] MQTT broker saved: %s\n", mqttHostBuf);
        } else {
            Serial.println("[WiFi] Setup failed or timed out — retrying...");
            delay(3000);
            ESP.restart();
        }
    }

    bool begin() {
        WiFi.mode(WIFI_STA);
        wm.setConfigPortalBlocking(true);
        wm.setConnectTimeout(20);
        wm.setCaptivePortalEnable(true);
        wm.setSaveConfigCallback([]() {
            Serial.println("[WiFi] Credentials saved to flash");
        });

        WiFiManagerParameter mqttParam(
            "mqtt_host", "MQTT broker (IP or hostname)", mqttHostBuf, sizeof(mqttHostBuf));

        wm.addParameter(&mqttParam);

        Serial.println("[WiFi] Attempting saved credentials...");
        Serial.println("[WiFi] If this fails, portal opens as 'EnvNode-Setup'");

        bool ok = wm.autoConnect("EnvNode-Setup", "envnode1234");
        if (ok) {
            strncpy(mqttHostBuf, mqttParam.getValue(), sizeof(mqttHostBuf) - 1);
            if (strlen(mqttHostBuf) == 0) {
                strncpy(mqttHostBuf, MQTT_HOST_DEFAULT, sizeof(mqttHostBuf) - 1);
            }
            applyPublicDns();
            DeviceState::wifiConnected = true;
            Serial.printf("[WiFi] Connected — IP: %s, RSSI: %d dBm\n",
                          WiFi.localIP().toString().c_str(), WiFi.RSSI());
            Serial.printf("[WiFi] MQTT broker: %s\n", mqttHostBuf);
            return true;
        }

        Serial.println("[WiFi] Could not connect — portal should have opened");
        return false;
    }

    bool isConnected() {
        return WiFi.status() == WL_CONNECTED;
    }

    int8_t rssi() {
        return isConnected() ? WiFi.RSSI() : 0;
    }

    void loop() {
        bool connected = isConnected();
        if (connected != DeviceState::wifiConnected) {
            DeviceState::wifiConnected = connected;
            if (!connected) {
                Serial.println("[WiFi] Lost connection — will reconnect automatically");
            }
        }
    }
}
