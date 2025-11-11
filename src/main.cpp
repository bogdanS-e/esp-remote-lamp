#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <WiFiManager.h>

#define TOUCH_PIN 5

ESP8266WebServer server(80);

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Lamp</title>
<style>
body {
  background:#0a0a0a;
  display:flex;
  justify-content:center;
  align-items:center;
  height:100vh;
  margin:0;
  font-family:sans-serif;
}
button {
  background:#222;
  color:#fff;
  border:none;
  border-radius:50%;
  width:120px;
  height:120px;
  font-size:1.2rem;
  cursor:pointer;
  box-shadow:0 0 20px #111 inset, 0 0 10px #000;
  transition:all 0.15s ease;
}
button:active {
  transform:scale(0.92);
  box-shadow:0 0 30px #00d0ff, 0 0 40px #00aaff inset;
  background:#00aaff;
  color:#000;
}
</style>
</head>
<body>
  <button onclick="tap()">Touch</button>
<script>
async function tap(){
  fetch('/touch');
  const b=document.querySelector('button');
  b.style.transform='scale(0.92)';
  b.style.boxShadow='0 0 30px #00d0ff,0 0 40px #00aaff inset';
  b.style.background='#00aaff';
  b.style.color='#000';
  setTimeout(()=>{
    b.style.transform='';
    b.style.boxShadow='0 0 20px #111 inset,0 0 10px #000';
    b.style.background='#222';
    b.style.color='#fff';
  },300);
}
</script>
</body>
</html>
)rawliteral";
  server.send(200, "text/html", html);
}

void setupMDNS() {
  if (MDNS.begin("lamp")) {
    MDNS.addService("lamp", "tcp", 80);
    MDNS.addServiceTxt("lamp", "tcp", "Version", "1.0");
    MDNS.addServiceTxt("lamp", "tcp", "Author", "Bogdan Seredenko");
  }
}

void simulateTouch() {
  digitalWrite(TOUCH_PIN, HIGH);
  delay(300);
  digitalWrite(TOUCH_PIN, LOW);
}

void handleTouch() {
  simulateTouch();
  server.send(200, "text/plain", "touched");
}

void setup() {
  pinMode(TOUCH_PIN, OUTPUT);
  digitalWrite(TOUCH_PIN, LOW);

  WiFiManager wm;
  wm.setConfigPortalBlocking(true);
  wm.autoConnect("SmartLamp");

  setupMDNS();

  server.on("/", handleRoot);
  server.on("/touch", handleTouch);
  server.begin();
}

void loop() {
  server.handleClient();
  MDNS.update();
}
