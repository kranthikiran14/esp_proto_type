const express = require('express');
const mqtt = require('mqtt');
const path = require('path');

const PORT = process.env.PORT || 3000;
const MQTT_URL = process.env.MQTT_URL || 'mqtt://127.0.0.1:1883';
const MAX_MESSAGES = 50;

const app = express();
const messages = [];
const sseClients = new Set();

app.use(express.static(path.join(__dirname, '../public')));

function broadcast(msg) {
  const data = `data: ${JSON.stringify(msg)}\n\n`;
  for (const res of sseClients) {
    res.write(data);
  }
}

function addMessage(topic, payload) {
  const entry = {
    id: Date.now(),
    time: new Date().toISOString(),
    topic,
    payload,
  };
  messages.unshift(entry);
  if (messages.length > MAX_MESSAGES) messages.pop();
  broadcast(entry);
  console.log(`[received] ${topic}`, JSON.stringify(payload));
  return entry;
}

app.get('/api/messages', (_req, res) => {
  res.json(messages);
});

app.get('/api/events', (req, res) => {
  res.setHeader('Content-Type', 'text/event-stream');
  res.setHeader('Cache-Control', 'no-cache');
  res.setHeader('Connection', 'keep-alive');
  res.flushHeaders();
  sseClients.add(res);
  req.on('close', () => sseClients.delete(res));
});

app.get('/api/health', (_req, res) => {
  res.json({ ok: true, mqtt: mqttClient.connected, count: messages.length });
});

const mqttClient = mqtt.connect(MQTT_URL);

mqttClient.on('connect', () => {
  console.log(`[mqtt] Connected to ${MQTT_URL}`);
  mqttClient.subscribe('envnode/+/telemetry', (err) => {
    if (err) console.error('[mqtt] Subscribe error:', err.message);
    else console.log('[mqtt] Listening on envnode/+/telemetry');
  });
  mqttClient.subscribe('envnode/+/status');
});

mqttClient.on('message', (topic, buf) => {
  let payload;
  try {
    payload = JSON.parse(buf.toString());
  } catch {
    payload = { raw: buf.toString() };
  }
  addMessage(topic, payload);
});

mqttClient.on('error', (err) => console.error('[mqtt]', err.message));

app.listen(PORT, () => {
  console.log(`[server] Receiver UI: http://localhost:${PORT}`);
  console.log('[server] Waiting for ESP32 telemetry...');
});
