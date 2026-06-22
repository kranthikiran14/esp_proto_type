#include "mqtt_client.h"
#include "device_state.h"
#include "wifi_connect.h"
#include "config.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

static WiFiClient wifiClient;
static PubSubClient mqtt(wifiClient);
static uint32_t lastReconnectAttempt = 0;
static uint32_t reconnectDelayMs = 1000;
static bool mqttWasConnected = false;

static String topicTelemetry() {
    return "envnode/" + DeviceState::deviceId + "/telemetry";
}

static String topicStatus() {
    return "envnode/" + DeviceState::deviceId + "/status";
}

static void publishOnlineStatus() {
    StaticJsonDocument<128> doc;
    doc["online"] = true;
    doc["fw_version"] = FW_VERSION;
    char buf[128];
    serializeJson(doc, buf, sizeof(buf));
    mqtt.publish(topicStatus().c_str(), buf, true);
}

static IPAddress resolveMqttHost(const char* host) {
    // Skip DNS for numeric IP
    IPAddress ip;
    if (ip.fromString(host)) return ip;

    // Known public brokers — PG WiFi often blocks DNS entirely
    if (strcasecmp(host, "broker.hivemq.com") == 0) return IPAddress(35, 157, 243, 170);
    if (strcasecmp(host, "test.mosquitto.org") == 0) return IPAddress(146, 71, 120, 106);

    if (WiFi.hostByName(host, ip)) return ip;

    Serial.printf("[MQTT] DNS failed for %s\n", host);
    return INADDR_NONE;
}

static bool connectMqtt() {
    const char* host = WifiConnect::mqttHost();
    IPAddress brokerIp = resolveMqttHost(host);
    if (brokerIp == INADDR_NONE) {
        Serial.printf("[MQTT] Cannot resolve broker: %s\n", host);
        return false;
    }

    mqtt.setServer(brokerIp, MQTT_PORT);
    mqtt.setBufferSize(512);
    mqtt.setSocketTimeout(8);

    String willTopic = topicStatus();
    StaticJsonDocument<64> willDoc;
    willDoc["online"] = false;
    char willPayload[64];
    serializeJson(willDoc, willPayload, sizeof(willPayload));

    Serial.printf("[MQTT] Step 3 — connecting to %s (%s):%d ...\n",
                  host, brokerIp.toString().c_str(), MQTT_PORT);

    if (mqtt.connect(DeviceState::deviceId.c_str(),
                     willTopic.c_str(), 1, true, willPayload)) {
        DeviceState::mqttConnected = true;
        reconnectDelayMs = 1000;
        publishOnlineStatus();
        Serial.println("[MQTT] Connected — ready to publish sensor data");
        return true;
    }

    Serial.printf("[MQTT] Failed (rc=%d). Is broker running? Check IP in WiFi portal.\n",
                  mqtt.state());
    return false;
}

namespace MqttClient {

    bool begin() {
        return connectMqtt();
    }

    void loop() {
        if (!WifiConnect::isConnected()) {
            DeviceState::mqttConnected = false;
            return;
        }

        bool connected = mqtt.connected();
        if (connected != mqttWasConnected) {
            mqttWasConnected = connected;
            DeviceState::mqttConnected = connected;
        }

        if (!connected) {
            if (millis() - lastReconnectAttempt > reconnectDelayMs) {
                lastReconnectAttempt = millis();
                connectMqtt();
                reconnectDelayMs = min(reconnectDelayMs * 2, (uint32_t)30000);
            }
        } else {
            mqtt.loop();
        }
    }

    bool isConnected() {
        return mqtt.connected();
    }

    bool publishTelemetry(const SensorReading& reading) {
        if (!mqtt.connected() || !reading.valid) return false;

        StaticJsonDocument<256> doc;
        doc["device_id"] = DeviceState::deviceId;
        doc["fw_version"] = FW_VERSION;
        doc["uptime_s"] = millis() / 1000;
        doc["rssi"] = WifiConnect::rssi();
        doc["temp_c"] = round(reading.tempC * 100) / 100.0;
        doc["humidity_pct"] = round(reading.humidityPct * 10) / 10.0;
        doc["sim_mode"] = reading.modeLabel;
        doc["sensor"] = "simulated";

        char buf[256];
        size_t len = serializeJson(doc, buf, sizeof(buf));
        bool ok = mqtt.publish(topicTelemetry().c_str(), buf, len);
        if (ok) {
            DeviceState::blinkLed(1, 50);
            Serial.printf("[MQTT] Published: %s\n", buf);
        } else {
            Serial.println("[MQTT] Publish failed");
        }
        return ok;
    }
}
