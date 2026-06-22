#pragma once

#include "sim_sensor.h"

namespace MqttClient {
    bool begin();
    void loop();
    bool isConnected();
    bool publishTelemetry(const SensorReading& reading);
}
