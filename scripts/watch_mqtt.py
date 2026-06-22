#!/usr/bin/env python3
"""Watch ESP32 MQTT messages — works with local or public broker."""
import json
import sys
import paho.mqtt.client as mqtt

BROKER = sys.argv[1] if len(sys.argv) > 1 else "broker.hivemq.com"
PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 1883

def on_connect(client, userdata, flags, reason_code, properties=None):
    print(f"Connected to {BROKER}:{PORT}")
    client.subscribe("envnode/#")
    print("Listening on envnode/#  (Ctrl+C to stop)\n")

def on_message(client, userdata, msg):
    try:
        payload = json.loads(msg.payload.decode())
        temp = payload.get("temp_c", "?")
        mode = payload.get("sim_mode", "")
        device = payload.get("device_id", "?")
        print(f"[{device}] {temp}°C  mode={mode}")
        print(f"  {msg.topic}: {msg.payload.decode()}\n")
    except Exception:
        print(f"{msg.topic}: {msg.payload.decode()}\n")

client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
client.on_connect = on_connect
client.on_message = on_message
print(f"Connecting to {BROKER}:{PORT} ...")
client.connect(BROKER, PORT, 60)
client.loop_forever()
