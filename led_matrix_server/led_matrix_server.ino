#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <ArduinoJson.h>

// ============== CONFIGURATION ==============
#define MATRIX_WIDTH  32
#define MATRIX_HEIGHT 8
#define MAX_DEVICES   4
#define CS_PIN 15 // D8
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW

const char* AP_SSID = "LEDMatrix";
const char* AP_PASS = "12345678";

// ============== GLOBALS ==============
MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);
ESP8266WebServer server(80);

// Clock Variables
bool clockMode = false;
int cH = 0, cM = 0, cS = 0;
unsigned long lastTick = 0;

void setCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET,POST,OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleOptions() { setCORS(); server.send(204); }

// Helper to draw text using MD_MAX72XX built-in fonts
void drawText(String text) {
  mx.clear();
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
  int col = MATRIX_WIDTH - 1; // Start from right side
  for (unsigned int i = 0; i < text.length(); i++) {
    uint8_t cBuf[8];
    int charLen = mx.getChar(text[i], sizeof(cBuf), cBuf);
    for (int c = 0; c < charLen; c++) {
      mx.setColumn(col--, cBuf[c]);
      if (col < 0) break;
    }
    col--; // Space between characters
    if (col < 0) break;
  }
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
}

void renderClock() {
  char timeStr[6];
  sprintf(timeStr, "%02d:%02d", cH, cM);
  drawText(String(timeStr));
}

void handleClock() {
  setCORS();
  if (server.method() == HTTP_OPTIONS) { server.send(204); return; }
  StaticJsonDocument<128> doc;
  deserializeJson(doc, server.arg("plain"));
  
  cH = doc["h"] | 0;
  cM = doc["m"] | 0;
  cS = doc["s"] | 0;
  clockMode = true;
  lastTick = millis();
  
  renderClock();
  server.send(200, "application/json", "{\"ok\":true}");
}

void handlePixel() {
  setCORS();
  if (server.method() == HTTP_OPTIONS) { server.send(204); return; }
  clockMode = false; // Disable clock when drawing
  StaticJsonDocument<128> doc;
  deserializeJson(doc, server.arg("plain"));
  int x = doc["x"] | 0; int y = doc["y"] | 0; int r = doc["r"] | 0;
  if (x >= 0 && x < MATRIX_WIDTH && y >= 0 && y < MATRIX_HEIGHT) {
    mx.setPoint(y, x, r > 0);
  }
  server.send(200, "application/json", "{\"ok\":true}");
}

void handlePixels() {
  setCORS();
  if (server.method() == HTTP_OPTIONS) { server.send(204); return; }
  clockMode = false;
  DynamicJsonDocument doc(16384);
  deserializeJson(doc, server.arg("plain"));
  JsonArray pixels = doc["pixels"];
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
  for (JsonObject px : pixels) {
    int x = px["x"] | 0; int y = px["y"] | 0; int r = px["r"] | 0;
    if (x >= 0 && x < MATRIX_WIDTH && y >= 0 && y < MATRIX_HEIGHT) {
      mx.setPoint(y, x, r > 0);
    }
  }
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleClear() {
  setCORS();
  if (server.method() == HTTP_OPTIONS) { server.send(204); return; }
  clockMode = false;
  mx.clear();
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleBrightness() {
  setCORS();
  if (server.method() == HTTP_OPTIONS) { server.send(204); return; }
  StaticJsonDocument<128> doc;
  deserializeJson(doc, server.arg("plain"));
  int b = doc["brightness"] | 20; 
  int mb = constrain(map(b, 1, 30, 0, 15), 0, 15);
  mx.control(MD_MAX72XX::INTENSITY, mb);
  server.send(200, "application/json", "{\"ok\":true}");
}

void setup() {
  Serial.begin(115200);
  mx.begin();
  mx.control(MD_MAX72XX::INTENSITY, 10); // Low brightness for 3.3V logic stability
  mx.clear();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  server.on("/api/clock", HTTP_POST, handleClock);
  server.on("/api/clock", HTTP_OPTIONS, handleOptions);
  server.on("/api/pixel", HTTP_POST, handlePixel);
  server.on("/api/pixel", HTTP_OPTIONS, handleOptions);
  server.on("/api/pixels", HTTP_POST, handlePixels);
  server.on("/api/pixels", HTTP_OPTIONS, handleOptions);
  server.on("/api/clear", HTTP_POST, handleClear);
  server.on("/api/clear", HTTP_OPTIONS, handleOptions);
  server.on("/api/brightness", HTTP_POST, handleBrightness);
  server.on("/api/brightness", HTTP_OPTIONS, handleOptions);

  server.begin();
}

void loop() {
  server.handleClient();

  if (clockMode) {
    if (millis() - lastTick >= 1000) {
      lastTick = millis();
      cS++;
      if (cS >= 60) {
        cS = 0;
        cM++;
        if (cM >= 60) {
          cM = 0;
          cH++;
          if (cH >= 24) cH = 0;
        }
        renderClock(); // Redraw matrix when the minute changes
      }
    }
  }
}