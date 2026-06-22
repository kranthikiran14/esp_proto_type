#pragma once

// Only MQTT port and timing — WiFi credentials come from the setup portal.

#define MQTT_HOST_DEFAULT "192.168.1.100"
#define MQTT_PORT 1883

#define PUBLISH_INTERVAL_MS 10000
#define SENSOR_READ_INTERVAL_MS 2000

#define STATUS_LED 2
