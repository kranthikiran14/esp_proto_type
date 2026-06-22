#!/usr/bin/env bash
# Quick test without npm — shows MQTT messages in terminal
# Requires: docker compose up -d

set -e
echo "Listening on envnode/+/telemetry (Ctrl+C to stop)"
echo "Flash ESP32 and complete WiFi setup — messages appear here"
echo "---"
docker compose exec mosquitto mosquitto_sub -t 'envnode/+/telemetry' -v
