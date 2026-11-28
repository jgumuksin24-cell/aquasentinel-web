const express = require('express');
const cors = require('cors');
const app = express();
const PORT = process.env.PORT || 3000;
app.use(cors());
app.use(express.json({ limit: '100kb' }));

// Prototype storage in RAM. Use a persistent database for production.
const records = [];
const latest = {};

app.get('/api/health', (_req, res) => res.json({ status: 'ok', service: 'AquaSentinel API', timestamp: new Date().toISOString() }));
app.get('/api/latest', (_req, res) => res.json({ latest }));
app.get('/api/history', (_req, res) => res.json({ history: records }));

app.post('/api/telemetry', (req, res) => {
  const body = req.body || {};
  const type = String(body.type || '').toLowerCase();
  if (!['viscosity', 'density'].includes(type)) return res.status(400).json({ error: 'type must be viscosity or density' });
  const record = {
    ...body,
    type,
    timestamp: body.timestamp || new Date().toISOString(),
    source: 'esp32'
  };
  records.push(record);
  if (records.length > 1000) records.shift();
  latest[type] = record;
  res.status(201).json({ ok: true, record });
});

app.listen(PORT, '0.0.0.0', () => console.log(`AquaSentinel API listening on http://localhost:${PORT}`));
