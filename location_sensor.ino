//// this is for the camera esp32
//
//#include <WiFi.h>
//#include <WebServer.h>
//#include <esp_camera.h>
//
//const char* WIFI_SSID = "16789";
//const char* WIFI_PASS = "39373937";
//
//WebServer server(80);
//
//#define PWDN_GPIO_NUM  -1
//#define RESET_GPIO_NUM -1
//#define XCLK_GPIO_NUM  15
//#define SIOD_GPIO_NUM  4
//#define SIOC_GPIO_NUM  5
//#define Y9_GPIO_NUM    16
//#define Y8_GPIO_NUM    17
//#define Y7_GPIO_NUM    18
//#define Y6_GPIO_NUM    12
//#define Y5_GPIO_NUM    10
//#define Y4_GPIO_NUM    8
//#define Y3_GPIO_NUM    9
//#define Y2_GPIO_NUM    11
//#define VSYNC_GPIO_NUM 6
//#define HREF_GPIO_NUM  7
//#define PCLK_GPIO_NUM  13
//
//bool cameraOK = false;
//
//void initCamera() {
//  Serial.println("Initializing camera...");
//  camera_config_t config;
//  config.ledc_channel = LEDC_CHANNEL_0;
//  config.ledc_timer   = LEDC_TIMER_0;
//  config.pin_d0       = Y2_GPIO_NUM;
//  config.pin_d1       = Y3_GPIO_NUM;
//  config.pin_d2       = Y4_GPIO_NUM;
//  config.pin_d3       = Y5_GPIO_NUM;
//  config.pin_d4       = Y6_GPIO_NUM;
//  config.pin_d5       = Y7_GPIO_NUM;
//  config.pin_d6       = Y8_GPIO_NUM;
//  config.pin_d7       = Y9_GPIO_NUM;
//  config.pin_xclk     = XCLK_GPIO_NUM;
//  config.pin_pclk     = PCLK_GPIO_NUM;
//  config.pin_vsync    = VSYNC_GPIO_NUM;
//  config.pin_href     = HREF_GPIO_NUM;
//  config.pin_sscb_sda = SIOD_GPIO_NUM;
//  config.pin_sscb_scl = SIOC_GPIO_NUM;
//  config.pin_pwdn     = PWDN_GPIO_NUM;
//  config.pin_reset    = RESET_GPIO_NUM;
//  config.xclk_freq_hz = 20000000;
//  config.pixel_format = PIXFORMAT_JPEG;
//  config.frame_size   = FRAMESIZE_VGA;
//  config.jpeg_quality = 12;
//  config.fb_count     = 2;
//  config.grab_mode    = CAMERA_GRAB_LATEST;
//
//  esp_err_t err = esp_camera_init(&config);
//  if (err != ESP_OK) {
//    Serial.printf("Camera FAILED: 0x%x\n", err);
//    cameraOK = false;
//  } else {
//    Serial.println("Camera OK!");
//    cameraOK = true;
//  }
//}
//
//void handleStream() {
//  WiFiClient client = server.client();
//
//  String response = "HTTP/1.1 200 OK\r\n";
//  response += "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n";
//  server.sendContent(response);
//
//  while (client.connected()) {
//    camera_fb_t* fb = esp_camera_fb_get();
//    if (!fb) { delay(100); continue; }
//
//    String header = "--frame\r\n";
//    header += "Content-Type: image/jpeg\r\n";
//    header += "Content-Length: " + String(fb->len) + "\r\n\r\n";
//
//    server.sendContent(header);
//    client.write(fb->buf, fb->len);
//    server.sendContent("\r\n");
//
//    esp_camera_fb_return(fb);
//    delay(30);  // ~30fps max
//  }
//}
//
//void setup() {
//  Serial.begin(115200);
//  delay(2000);
//  Serial.println("Booting...");
//
//  initCamera();
//
//  WiFi.begin(WIFI_SSID, WIFI_PASS);
//  Serial.print("Connecting to WiFi");
//  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
//  Serial.println("\nIP: " + WiFi.localIP().toString());
//
//  server.on("/ping", []() {
//    server.send(200, "application/json", "{\"status\":\"pong\"}");
//  });
//
//  server.on("/capture", []() {
//    if (!cameraOK) { server.send(500, "text/plain", "Camera not ready"); return; }
//    camera_fb_t* fb = esp_camera_fb_get();
//    if (!fb)       { server.send(500, "text/plain", "Capture failed");   return; }
//    server.sendHeader("Content-Type", "image/jpeg");
//    server.send_P(200, "image/jpeg", (const char*)fb->buf, fb->len);
//    esp_camera_fb_return(fb);
//  });
//
//  server.on("/docs", []() {
//  String docs = R"(
//{
//  "device": "GOOUUU ESP32-S3-CAM",
//  "description": "ESP32-S3 camera server with GPS and LED control",
//  "base_url": "http://192.168.137.52",
//  "endpoints": [
//    {
//      "path": "/ping",
//      "method": "GET",
//      "description": "Health check",
//      "response": {"status": "pong"}
//    },
//    {
//      "path": "/capture",
//      "method": "GET",
//      "description": "Take a single JPEG photo",
//      "response": "image/jpeg binary"
//    },
//    {
//      "path": "/stream",
//      "method": "GET",
//      "description": "MJPEG video stream for YOLO inference. Keep connection open.",
//      "response": "multipart/x-mixed-replace stream of JPEG frames"
//    },
//    {
//      "path": "/gps",
//      "method": "GET",
//      "description": "Get current GPS location",
//      "response": {"lat": 0.0, "lng": 0.0, "sats": 0, "kmh": 0.0}
//    },
//    {
//      "path": "/led",
//      "method": "POST",
//      "description": "Control LED strip",
//      "params": {
//        "state": "on or off",
//        "brightness": "0-255"
//      },
//      "example": "/led?state=on&brightness=200",
//      "response": {"led": "on", "brightness": 200}
//    },
//    {
//      "path": "/status",
//      "method": "GET",
//      "description": "Device status and IP address",
//      "response": {"status": "ok", "ip": "192.168.137.52"}
//    },
//    {
//      "path": "/docs",
//      "method": "GET",
//      "description": "This documentation"
//    }
//  ]
//}
//)";
//  server.send(200, "application/json", docs);
//});
//
//  server.on("/stream", handleStream);
//
//  server.begin();
//  Serial.println("Server ready!");
//  Serial.println("Stream: http://" + WiFi.localIP().toString() + "/stream");
//}
//
//void loop() {
//  server.handleClient();
//}
