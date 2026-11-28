# AquaSentinel Web Dashboard

Prototype dashboard sesuai proposal: login username, pilihan modul Viscosity/Density, overview, measurement form, live sensor panel, history, CSV export, settings, dan REST API untuk ESP32.

## 1. Menjalankan dashboard (demo saja)
Buka `index.html` langsung di browser. Login demo:
- Username: `operator`
- Password: `Aqua123!`

Mode ini dapat diuji tanpa ESP32/backend. Perhitungan manual dan history tersimpan sementara selama halaman terbuka.

## 2. Menjalankan backend untuk integrasi ESP32
Butuh Node.js 18+.

```bash
cd backend
npm install
npm start
```

Backend berjalan pada `http://localhost:3000`.
Atur API URL di Settings dashboard menjadi `http://localhost:3000`, lalu tekan Test connection.

Endpoint:
- `GET /api/health`
- `GET /api/latest`
- `GET /api/history`
- `POST /api/telemetry`

Contoh payload viscosity:
```json
{
  "type": "viscosity",
  "sample_id": "SAMPLE-001",
  "temperature_c": 25.4,
  "travel_time_ms": 1280,
  "distance_mm": 100,
  "velocity_m_s": 0.078125,
  "viscosity_mpas": 125.6
}
```

Contoh payload density:
```json
{
  "type": "density",
  "sample_id": "SAMPLE-002",
  "temperature_c": 25.2,
  "mass_g": 98.6,
  "volume_ml": 100,
  "density_g_ml": 0.986
}
```

## 3. ESP32
Buka `esp32/AquaSentinel_ESP32_HTTP.ino`, ubah `WIFI_SSID`, `WIFI_PASSWORD`, dan `SERVER_URL`.
`SERVER_URL` harus menunjuk ke IP komputer yang menjalankan backend, misalnya `http://192.168.1.10:3000/api/telemetry` (bukan localhost dari ESP32).
Upload firmware. Buka Serial Monitor 115200.

Firmware contoh hanya menunjukkan pola pengiriman HTTP dan placeholder fungsi pembacaan. Hubungkan `readViscosity...()` dan `readDensity...()` dengan kode sensor final yang sudah diuji. Jangan menganggap nilai placeholder sebagai hasil alat sebenarnya.

## 4. Penting sebelum penggunaan penelitian
- Login browser adalah DEMO, tidak aman untuk dipakai di jaringan publik.
- Backend menyimpan data di RAM dan akan kosong ketika server restart. Tambahkan database persisten (misalnya Firebase/SQLite) sebelum pemakaian operasional.
- ESP32 dan komputer server harus berada pada jaringan yang saling terhubung.
- CORS pada contoh dibuka untuk prototipe lokal; batasi origin dan tambahkan autentikasi API untuk deployment.
- Rumus viskositas memakai pendekatan Stokes sederhana. Validasi kecepatan terminal, rasio diameter bola-tabung, koreksi dinding, temperatur, dan kalibrasi terhadap alat referensi seperti tertulis di proposal.
- Heater tidak dikendalikan dari dashboard pada versi ini. Kendali heater dan thermal cutoff harus tetap dilakukan dan diproteksi di perangkat keras/firmware sesuai proposal.
- Dashboard hanya menampilkan temperatur dan data pengukuran yang diterima. Jangan mengaktifkan heater dari web sebelum protokol keselamatan dan autentikasi dirancang.

## 5. Struktur
```
AquaSentinel_Web/
  index.html
  README.md
  backend/
    package.json
    server.js
  esp32/
    AquaSentinel_ESP32_HTTP.ino
```
