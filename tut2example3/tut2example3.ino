#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

// WiFi
const char* ssid = "Bertovic";
const char* password = "18072019";
const char* mdnsName = "led-control";

// LED
#define LED_PIN 2

WebServer server(80);
bool ledState = false;

// ---------- WEB ----------
void handleRoot() {
  server.send(200, "text/html",
    "<!DOCTYPE html>"
    "<html>"
    "<head>"
    "<meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width, initial-scale=1'>"
    "<title>ESP32 LED</title>"

    "<style>"
    "body{font-family:Arial,sans-serif;background:#f4f4f4;padding:30px;}"
    ".box{background:#fff;padding:20px;border-radius:10px;max-width:300px;}"
    "button{width:100%;padding:14px;font-size:18px;margin-top:10px;}"
    ".on{background:#2ecc71;color:white;border:none;}"
    ".off{background:#e74c3c;color:white;border:none;}"
    ".status{margin-top:15px;font-size:18px;}"
    "</style>"

    "</head>"
    "<body>"

    "<div class='box'>"
    "<h2>ESP32 LED Control</h2>"

    "<form action='/on' method='get'>"
    "<button class='on' type='submit'>ON</button>"
    "</form>"

    "<form action='/off' method='get'>"
    "<button class='off' type='submit'>OFF</button>"
    "</form>"

    "<div class='status'>Status: <b>" + String(ledState ? "ON" : "OFF") + "</b></div>"
    "</div>"

    "</body>"
    "</html>"
  );
}

void handleOn() {
  ledState = true;
  digitalWrite(LED_PIN, HIGH);
  handleRoot();
  Serial.println("LED ON");
}

void handleOff() {
  ledState = false;
  digitalWrite(LED_PIN, LOW);
  handleRoot();
  Serial.println("LED Off");
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);


  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println("WiFi Connected");

  MDNS.begin(mdnsName);

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
}

// ---------- LOOP ----------
void loop() {
  server.handleClient();
}

