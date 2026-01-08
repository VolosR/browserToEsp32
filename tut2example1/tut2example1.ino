#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

const char* ssid = "Bertovic";
const char* password = "18072019";
const char* mdnsName = "led-control";

#define LED_PIN 2

WebServer server(80);
bool ledState = false;

void handleRoot() {
  server.send(200, "text/html",
    "<!DOCTYPE html>"
    "<html>"
    "<body>"
    "<h2>ESP32 LED</h2>"
    "<p><a href='/on'>ON</a></p>"
    "<p><a href='/off'>OFF</a></p>"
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

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println("WiFi Connected");

  MDNS.begin(mdnsName);

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
}

void loop() {
  server.handleClient();
}
