#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

const char* ssid = "Bertovic";
const char* password = "18072019";
const char* mdnsName = "led-control";

// LED
#define LED_PIN 2

WebServer server(80);
bool ledState = false;

// ---------- WEB ----------
void handleRoot() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 LED</title>

  <link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;600;800&display=swap" rel="stylesheet">

  <style>
    html, body {
      height: 100%;
      margin: 0;
      font-family: Inter, system-ui, sans-serif;
      background: linear-gradient(135deg, #0b1020, #0e1628);
      color: rgba(255,255,255,0.92);
    }
    .wrap {
      height: 100%;
      display: grid;
      place-items: center;
      padding: 24px;
      box-sizing: border-box;
    }
    .card {
      width: min(420px, 100%);
      padding: 22px;
      border-radius: 18px;
      background: rgba(255,255,255,0.06);
      border: 1px solid rgba(255,255,255,0.10);
      backdrop-filter: blur(10px);
    }
    .title {
      font-size: 0.9rem;
      letter-spacing: 0.08em;
      text-transform: uppercase;
      color: rgba(255,255,255,0.65);
    }
    .big {
      margin-top: 10px;
      font-size: 2.2rem;
      font-weight: 800;
    }
    .status {
      margin-top: 6px;
      font-size: 1rem;
      color: rgba(255,255,255,0.75);
    }
    .row {
      margin-top: 18px;
      display: grid;
      grid-template-columns: 1fr 1fr;
      gap: 12px;
    }
    button {
      padding: 14px 12px;
      font-size: 1.05rem;
      font-weight: 600;
      border: 0;
      border-radius: 12px;
      cursor: pointer;
      transition: transform 0.05s ease;
    }
    button:active { transform: scale(0.98); }
    .on  { background: #2ecc71; color: #06210f; }
    .off { background: #e74c3c; color: white; }
    .pill {
      margin-top: 14px;
      display: inline-block;
      padding: 8px 12px;
      border-radius: 999px;
      background: rgba(255,255,255,0.06);
      border: 1px solid rgba(255,255,255,0.10);
      color: rgba(255,255,255,0.70);
      font-size: 0.9rem;
    }
  </style>
</head>

<body>
  <div class="wrap">
    <div class="card">
      <div class="title">ESP32 Control</div>
      <div class="big">LED: <span id="stateText">...</span></div>
      <div class="status" id="statusLine">Connecting...</div>

      <div class="row">
        <button class="on"  id="btnOn">ON</button>
        <button class="off" id="btnOff">OFF</button>
      </div>

      <div class="pill">Open: <b>http://esp32-led.local</b></div>
    </div>
  </div>

  <script>
    async function getState(){
      const r = await fetch('/state', { cache: 'no-store' });
      const s = (await r.text()).trim();
      return (s === '1');
    }

    function render(isOn){
      document.getElementById('stateText').textContent = isOn ? 'ON' : 'OFF';
      document.getElementById('statusLine').textContent = isOn ? 'LED is ON' : 'LED is OFF';
    }

    async function refresh(){
      try{
        const isOn = await getState();
        render(isOn);
      }catch(e){
        document.getElementById('statusLine').textContent = 'Disconnected...';
      }
    }

    document.getElementById('btnOn').onclick = async () => {
      await fetch('/on', { cache: 'no-store' });
      refresh();
    };

    document.getElementById('btnOff').onclick = async () => {
      await fetch('/off', { cache: 'no-store' });
      refresh();
    };

    refresh();
    setInterval(refresh, 2000); // optional: keep UI synced every 2s
  </script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}

void handleOn() {
  ledState = true;
  digitalWrite(LED_PIN, HIGH);
  server.send(200, "text/plain", "OK");
}

void handleOff() {
  ledState = false;
  digitalWrite(LED_PIN, LOW);
  server.send(200, "text/plain", "OK");
}

void handleState() {
  server.send(200, "text/plain", ledState ? "1" : "0");
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  if (MDNS.begin(mdnsName)) {
    MDNS.addService("http", "tcp", 80);
    Serial.print("Open: http://");
    Serial.print(mdnsName);
    Serial.println(".local/");
  }

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/state", handleState);

  server.begin();
}

// ---------- LOOP ----------
void loop() {
  server.handleClient();
}
