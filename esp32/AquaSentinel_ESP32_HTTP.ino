#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// Set these values before upload.
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
// Use the computer's LAN IP address, not localhost.
const char* SERVER_URL = "http://192.168.1.10:3000/api/telemetry";

unsigned long lastSend = 0;
const unsigned long SEND_INTERVAL_MS = 5000;

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected. ESP32 IP: ");
  Serial.println(WiFi.localIP());
}

// TODO: Replace these demo values with values from your calibrated sensors.
void sendViscosityDemo() {
  const float temperatureC = 25.4;
  const float travelTimeMs = 1280.0;
  const float distanceMm = 100.0;
  const float velocityMs = (distanceMm / 1000.0) / (travelTimeMs / 1000.0);
  const float viscosityMpas = 125.6; // Replace with validated Stokes/correction calculation.

  StaticJsonDocument<384> doc;
  doc["type"] = "viscosity";
  doc["sample_id"] = "ESP32-VISCO-DEMO";
  doc["temperature_c"] = temperatureC;
  doc["travel_time_ms"] = travelTimeMs;
  doc["distance_mm"] = distanceMm;
  doc["velocity_m_s"] = velocityMs;
  doc["viscosity_mpas"] = viscosityMpas;
  postJson(doc);
}

void sendDensityDemo() {
  const float temperatureC = 25.2;
  const float massG = 98.6;    // Replace with calibrated HX711 net mass.
  const float volumeMl = 100.0; // Enter measured volumetric sample volume.
  const float density = massG / volumeMl;

  StaticJsonDocument<384> doc;
  doc["type"] = "density";
  doc["sample_id"] = "ESP32-DENS-DEMO";
  doc["temperature_c"] = temperatureC;
  doc["mass_g"] = massG;
  doc["volume_ml"] = volumeMl;
  doc["density_g_ml"] = density;
  postJson(doc);
}

void postJson(JsonDocument& doc) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected; telemetry not sent.");
    return;
  }
  String payload;
  serializeJson(doc, payload);
  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");
  int code = http.POST(payload);
  Serial.printf("HTTP status: %d\n", code);
  if (code > 0) Serial.println(http.getString());
  else Serial.println(http.errorToString(code));
  http.end();
}

void setup() {
  Serial.begin(115200);
  connectWiFi();
  Serial.println("AquaSentinel HTTP telemetry prototype ready.");
}

void loop() {
  if (millis() - lastSend >= SEND_INTERVAL_MS) {
    lastSend = millis();
    // Demo sends both payload types in turn. Replace with actual selected measurement events.
    static bool sendViscosity = true;
    if (sendViscosity) sendViscosityDemo();
    else sendDensityDemo();
    sendViscosity = !sendViscosity;
  }
}
