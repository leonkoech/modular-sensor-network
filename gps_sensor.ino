#include <WiFi.h>
#include <WebServer.h>
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>

const char* WIFI_SSID = "16789";
const char* WIFI_PASS = "39373937";

TinyGPSPlus gps;
HardwareSerial gpsSerial(2);  // UART2

WebServer server(80);

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);  // RX=16, TX=17
  delay(1000);
  Serial.println("Booting GPS server...");

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nIP: " + WiFi.localIP().toString());

  // GPS data
  server.on("/gps", []() {
    String json;
    if (gps.location.isValid()) {
      json = "{\"lat\":"    + String(gps.location.lat(), 6) +
             ",\"lng\":"    + String(gps.location.lng(), 6) +
             ",\"sats\":"   + String(gps.satellites.value()) +
             ",\"kmh\":"    + String(gps.speed.kmph()) +
             ",\"alt_m\":"  + String(gps.altitude.meters()) +
             ",\"fix\":true}";
    } else {
      json = "{\"fix\":false,\"sats\":" + String(gps.satellites.value()) +
             ",\"chars_processed\":" + String(gps.charsProcessed()) + "}";
    }
    server.send(200, "application/json", json);
  });

  // Health check
  server.on("/ping", []() {
    server.send(200, "application/json", "{\"status\":\"pong\",\"device\":\"gps-node\"}");
  });

  // Status
  server.on("/status", []() {
    String json = "{\"fix\":"  + String(gps.location.isValid() ? "true" : "false") +
                  ",\"sats\":" + String(gps.satellites.value()) +
                  ",\"ip\":\""  + WiFi.localIP().toString() + "\"}";
    server.send(200, "application/json", json);
  });

  // Docs
  server.on("/docs", []() {
    String docs = R"({
  "device": "ESP32 WROOM-32 GPS Node",
  "description": "Dedicated GPS server using Neo-6M module",
  "endpoints": [
    {
      "path": "/gps",
      "method": "GET",
      "description": "Current GPS location",
      "response_fix": {"lat": 0.0, "lng": 0.0, "sats": 0, "kmh": 0.0, "alt_m": 0.0, "fix": true},
      "response_no_fix": {"fix": false, "sats": 0, "chars_processed": 0}
    },
    {
      "path": "/ping",
      "method": "GET",
      "description": "Health check"
    },
    {
      "path": "/status",
      "method": "GET",
      "description": "Fix status, satellite count, IP"
    },
    {
      "path": "/docs",
      "method": "GET",
      "description": "This documentation"
    }
  ]
})";
    server.send(200, "application/json", docs);
  });

  server.begin();
  Serial.println("GPS server ready!");
  Serial.println("Docs: http://" + WiFi.localIP().toString() + "/docs");
  Serial.println("GPS:  http://" + WiFi.localIP().toString() + "/gps");
}

void loop() {
  // Feed GPS continuously
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }
  server.handleClient();
}
