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
    "<body>"
    "<h2>ESP32 LED Control</h2>"

    "<form action='/on' method='get'>"
    "<button type='submit'>ON</button>"
    "</form>"

    "<br>"

    "<form action='/off' method='get'>"
    "<button type='submit'>OFF</button>"
    "</form>"

    "<p>Status: " + String(ledState ? "ON" : "OFF") + "</p>"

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
