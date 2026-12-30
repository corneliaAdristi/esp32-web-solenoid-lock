/*
 * ESP32 web-controlled solenoid lock
 *
 * The ESP32 joins a Wi-Fi network and serves a small page with an OPEN and
 * a CLOSE button. OPEN energises the relay that drives the solenoid lock.
 * The lock closes again by itself after OPEN_TIME_MS, so it cannot be left
 * open by accident.
 *
 * Board : ESP32 dev board (Arduino core for ESP32)
 * Wiring: GPIO 4 -> relay module IN, relay contact in series with the
 *         12 V solenoid supply. See README.md.
 */

#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi network the lock joins. Fill these in before uploading.
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

const int RELAY_PIN = 4;
const int RELAY_ON  = HIGH;              // set to LOW for an active-low relay module
const int RELAY_OFF = (RELAY_ON == HIGH) ? LOW : HIGH;
const unsigned long OPEN_TIME_MS = 2000; // how long the lock stays open

WebServer server(80);

bool lockOpen = false;
unsigned long openedAt = 0;

void openLock() {
  digitalWrite(RELAY_PIN, RELAY_ON);
  lockOpen = true;
  openedAt = millis();
  Serial.println("Lock open");
}

void closeLock() {
  digitalWrite(RELAY_PIN, RELAY_OFF);
  lockOpen = false;
  Serial.println("Lock closed");
}

String buildPage() {
  String page;
  page += "<!DOCTYPE html><html><head>";
  page += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  page += "<title>Solenoid Lock</title>";
  page += "<style>";
  page += "body { font-family: Helvetica, sans-serif; text-align: center; margin-top: 40px; }";
  page += ".button { display: inline-block; width: 250px; border: none; color: white;";
  page += " padding: 16px 0; text-decoration: none; font-size: 30px; margin: 8px; }";
  page += ".open { background-color: #0000ff; }";
  page += ".close { background-color: #cd5c5c; }";
  page += "</style></head><body>";
  page += "<h1>Solenoid Lock</h1>";
  page += "<p>Status: ";
  page += lockOpen ? "OPEN" : "CLOSED";
  page += "</p>";
  page += "<p><a class=\"button open\" href=\"/on\">OPEN</a></p>";
  page += "<p><a class=\"button close\" href=\"/off\">CLOSE</a></p>";
  page += "</body></html>";
  return page;
}

void handleRoot() {
  server.send(200, "text/html", buildPage());
}

void handleOpen() {
  openLock();
  server.send(200, "text/html", buildPage());
}

void handleClose() {
  closeLock();
  server.send(200, "text/html", buildPage());
}

void handleNotFound() {
  server.send(404, "text/plain", "Not found");
}

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);   // start locked

  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected. Open http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleOpen);
  server.on("/off", handleClose);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();

  // close the lock again once the open time has passed
  if (lockOpen && millis() - openedAt >= OPEN_TIME_MS) {
    closeLock();
  }
}
