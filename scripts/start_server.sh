#!/usr/bin/env bash
# Start MQTT broker + receiver (run in separate terminals if needed)
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
PC_IP=$(hostname -I | awk '{print $1}')

echo "Your PC IP (use this in ESP WiFi portal): $PC_IP"
echo ""

cd "$ROOT"

if command -v docker >/dev/null && docker info >/dev/null 2>&1; then
  echo "Starting Mosquitto via Docker..."
  docker compose up -d
elif command -v mosquitto >/dev/null; then
  echo "Starting local Mosquitto..."
  mosquitto -c "$ROOT/server/mosquitto/mosquitto.conf" -d
else
  echo "Install MQTT broker first:"
  echo "  sudo apt install docker.io   OR   sudo apt install mosquitto"
  echo "  sudo docker compose up -d"
  exit 1
fi

echo ""
echo "MQTT broker should be on port 1883"
echo ""
echo "To see ESP32 data in terminal (no npm needed):"
echo "  mosquitto_sub -h localhost -t 'envnode/+/telemetry' -v"
echo ""
echo "Or start web receiver:"
echo "  cd server && npm install && npm start"
echo "  open http://localhost:3000"
