#include <Arduino.h>
#include <WiFiManager.h>
#include "config.h"
#include "device_state.h"
#include "sim_sensor.h"
#include "wifi_connect.h"
#include "mqtt_client.h"

static SensorReading lastReading;
static uint32_t lastSensorRead = 0;
static uint32_t lastPublish = 0;
static uint32_t bootBtnDownMs = 0;
static bool portalRequested = false;

static void checkBootButton() {
    if (digitalRead(0) == LOW) {
        if (bootBtnDownMs == 0) bootBtnDownMs = millis();
        if (millis() - bootBtnDownMs > 3000 && !portalRequested) {
            portalRequested = true;
            Serial.println("[Setup] BOOT held 3s — clearing WiFi and reopening portal");
            WiFiManager wm;
            wm.resetSettings();
            ESP.restart();
        }
    } else {
        bootBtnDownMs = 0;
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    pinMode(0, INPUT_PULLUP);

    Serial.println();
    Serial.println("========================================");
    Serial.println("  EnvNode — ESP32 Simulated Sensor");
    Serial.println("  Follow docs/STEP_BY_STEP.md");
    Serial.println("========================================");

    DeviceState::init();
    SimSensor::begin();

    Serial.println();
    Serial.println("[Step 1] WiFi setup — portal opens if not configured");
    if (!WifiConnect::begin()) {
        Serial.println("[Step 1] WiFi not connected yet");
    }

    if (WifiConnect::isConnected()) {
        Serial.println();
        Serial.println("[Step 2] WiFi OK — connecting to MQTT broker");
        MqttClient::begin();
    }

    Serial.println();
    Serial.println("[Step 4] Ready. Type 'help' in serial for sensor commands.");
    Serial.println("         Open http://localhost:3000 to see received data.");
}

void loop() {
    checkBootButton();

    if (Serial.available()) {
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();
        cmd.toLowerCase();
        if (cmd == "wifi setup") {
            WifiConnect::startConfigPortal();
            MqttClient::begin();
        } else {
            SimSensor::processCommand(cmd);
        }
    }

    WifiConnect::loop();
    MqttClient::loop();

    if (millis() - lastSensorRead >= SENSOR_READ_INTERVAL_MS) {
        lastSensorRead = millis();
        lastReading = SimSensor::read();
        Serial.printf("[SimSensor] temp=%.1f°C  humidity=%.0f%%  mode=%s\n",
                      lastReading.tempC, lastReading.humidityPct, lastReading.modeLabel);
    }

    if (millis() - lastPublish >= PUBLISH_INTERVAL_MS) {
        lastPublish = millis();
        if (MqttClient::isConnected()) {
            Serial.println("[Step 5] Sending data to portal...");
            MqttClient::publishTelemetry(lastReading);
        } else if (WifiConnect::isConnected()) {
            Serial.println("[Step 3] Waiting for MQTT — is broker + server running?");
        }
    }

    DeviceState::setLed(WifiConnect::isConnected() && MqttClient::isConnected());
    delay(50);
}
