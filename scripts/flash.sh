#!/usr/bin/env bash
# Flash EnvNode firmware and open serial monitor
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT/firmware"

echo "=== Checking for ESP32 USB port ==="
PORTS=$(../.venv/bin/pio device list 2>/dev/null | grep -E 'usb|USB|ACM|UART|CP210|CH340|Silicon' || true)
if ! ls /dev/ttyUSB* /dev/ttyACM* 2>/dev/null; then
  echo ""
  echo "ERROR: No ESP32 serial port found."
  echo "  - Use a DATA USB cable (not charge-only)"
  echo "  - Try another USB port"
  echo "  - Unplug/replug and run: ls /dev/ttyUSB* /dev/ttyACM*"
  exit 1
fi

echo ""
echo "=== Uploading firmware ==="
../.venv/bin/pio run -t upload

echo ""
echo "=== Serial monitor (115200) — Ctrl+C to exit ==="
../.venv/bin/pio device monitor
