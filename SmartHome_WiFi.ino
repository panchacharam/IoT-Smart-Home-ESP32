// ============================================================
//   SMART HOME - Full Code + WiFi Dashboard
//   ESP32 | All Sensors | OLED | RFID | Servo | Relays
//   WiFi: Async Web Server with live auto-refresh dashboard
// ============================================================

// ─── LIBRARIES ───────────────────────────────────────────────
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <ESP32Servo.h>
#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>
#include <WebServer.h>

// ─── WiFi CREDENTIALS ────────────────────────────────────────
const char* ssid     = "OPPOA785G";   // <-- Change this
const char* password = "bala@2005";   // <-- Change this

// ─── PIN DEFINITIONS ─────────────────────────────────────────
#define DHT_PIN       4
#define DHT_TYPE      DHT11
#define RFID_SS_PIN   5
#define RFID_RST_PIN  2
#define OLED_SDA      21
#define OLED_SCL      22
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_ADDR     0x3C
#define RELAY1_PIN    26
#define RELAY2_PIN    25
#define RELAY3_PIN    15    // Moved from 12 to 15
#define BUZZER_PIN    13
#define SERVO_PIN     16
#define PIR_PIN       14
#define SOUND_PIN     27
#define TRIG_PIN      32
#define ECHO_PIN      33
#define MQ_PIN        34
#define LDR_PIN       35

// ─── OBJECTS ─────────────────────────────────────────────────
DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);
Servo doorServo;
WebServer server(80);

// ─── AUTHORIZED RFID UID ─────────────────────────────────────
byte authorizedUID[]  = {0xC3, 0x13, 0x82, 0x14};  // Your card UID
byte authorizedUIDLen = 4;

// ─── GLOBAL STATE ────────────────────────────────────────────
float temperature = 0, humidity = 0;
int   gasValue    = 0;
bool  motionDetected = false;
bool  soundDetected  = false;
bool  lightIsBright  = false;
float distanceCm     = 0;
bool  doorOpen       = false;
bool  rfidOK         = false;
bool  relay1State    = true;
bool  relay2State    = false;
bool  relay3State    = true;
String lastRFIDCard  = "None";
String lastRFIDStatus = "---";

int  oledPage = 1;
unsigned long lastPageSwitch = 0;
unsigned long lastSensorRead = 0;
const int PAGE_INTERVAL   = 2000;
const int SENSOR_INTERVAL = 1000;
const int GAS_THRESHOLD   = 400;
const int DIST_THRESHOLD  = 20;

// ════════════════════════════════════════════════════════════
//   HTML DASHBOARD
// ════════════════════════════════════════════════════════════
String buildDashboard() {
  String html = R"rawhtml(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Smart Home</title>
<style>
  @import url('https://fonts.googleapis.com/css2?family=Share+Tech+Mono&family=Rajdhani:wght@400;600;700&display=swap');

  :root {
    --bg:     #0a0e1a;
    --panel:  #0f1628;
    --border: #1a2a4a;
    --cyan:   #00e5ff;
    --green:  #00ff88;
    --red:    #ff3355;
    --yellow: #ffd600;
    --text:   #c8d8f0;
    --dim:    #4a6080;
  }

  * { margin: 0; padding: 0; box-sizing: border-box; }

  body {
    background: var(--bg);
    color: var(--text);
    font-family: 'Rajdhani', sans-serif;
    min-height: 100vh;
    padding: 16px;
  }

  header {
    text-align: center;
    padding: 20px 0 10px;
    border-bottom: 1px solid var(--border);
    margin-bottom: 20px;
  }

  header h1 {
    font-size: 2rem;
    font-weight: 700;
    letter-spacing: 6px;
    color: var(--cyan);
    text-transform: uppercase;
  }

  header p {
    font-family: 'Share Tech Mono', monospace;
    font-size: 0.75rem;
    color: var(--dim);
    margin-top: 4px;
  }

  .ip-badge {
    display: inline-block;
    background: #0a1a2a;
    border: 1px solid var(--cyan);
    color: var(--cyan);
    font-family: 'Share Tech Mono', monospace;
    font-size: 0.7rem;
    padding: 2px 10px;
    border-radius: 20px;
    margin-top: 6px;
  }

  .grid {
    display: grid;
    grid-template-columns: repeat(auto-fit, minmax(150px, 1fr));
    gap: 12px;
    margin-bottom: 16px;
  }

  .card {
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 10px;
    padding: 16px 12px;
    text-align: center;
    position: relative;
    overflow: hidden;
  }

  .card::before {
    content: '';
    position: absolute;
    top: 0; left: 0; right: 0;
    height: 2px;
    background: var(--cyan);
    opacity: 0.4;
  }

  .card.alert::before { background: var(--red); opacity: 1; }
  .card.ok::before    { background: var(--green); opacity: 1; }

  .card-label {
    font-size: 0.65rem;
    letter-spacing: 3px;
    color: var(--dim);
    text-transform: uppercase;
    margin-bottom: 8px;
  }

  .card-value {
    font-family: 'Share Tech Mono', monospace;
    font-size: 1.6rem;
    font-weight: 700;
    color: var(--cyan);
    line-height: 1;
  }

  .card-value.green  { color: var(--green); }
  .card-value.red    { color: var(--red); }
  .card-value.yellow { color: var(--yellow); }

  .card-unit {
    font-size: 0.7rem;
    color: var(--dim);
    margin-top: 4px;
  }

  /* Relay Controls */
  .relay-section {
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 10px;
    padding: 16px;
    margin-bottom: 16px;
  }

  .relay-section h2 {
    font-size: 0.65rem;
    letter-spacing: 3px;
    color: var(--dim);
    text-transform: uppercase;
    margin-bottom: 14px;
  }

  .relay-grid {
    display: grid;
    grid-template-columns: repeat(3, 1fr);
    gap: 10px;
  }

  .relay-btn {
    padding: 12px 8px;
    border-radius: 8px;
    border: 1px solid var(--border);
    background: #0a1020;
    color: var(--text);
    font-family: 'Rajdhani', sans-serif;
    font-size: 0.85rem;
    font-weight: 600;
    letter-spacing: 1px;
    cursor: pointer;
    text-align: center;
    text-decoration: none;
    display: block;
    transition: all 0.2s;
  }

  .relay-btn.on {
    background: rgba(0,255,136,0.1);
    border-color: var(--green);
    color: var(--green);
  }

  .relay-btn.off {
    background: rgba(255,51,85,0.08);
    border-color: var(--red);
    color: var(--red);
  }

  .relay-name {
    font-size: 0.65rem;
    color: var(--dim);
    letter-spacing: 2px;
    margin-bottom: 4px;
  }

  .relay-state {
    font-size: 1rem;
    font-weight: 700;
  }

  /* Door control */
  .door-section {
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 10px;
    padding: 16px;
    margin-bottom: 16px;
    display: flex;
    align-items: center;
    justify-content: space-between;
    gap: 12px;
  }

  .door-info { flex: 1; }
  .door-info h2 {
    font-size: 0.65rem;
    letter-spacing: 3px;
    color: var(--dim);
    text-transform: uppercase;
    margin-bottom: 6px;
  }

  .door-state {
    font-family: 'Share Tech Mono', monospace;
    font-size: 1.3rem;
    font-weight: 700;
  }

  .rfid-info {
    font-size: 0.7rem;
    color: var(--dim);
    margin-top: 4px;
    font-family: 'Share Tech Mono', monospace;
  }

  .door-btn {
    padding: 10px 20px;
    border-radius: 8px;
    border: none;
    font-family: 'Rajdhani', sans-serif;
    font-size: 0.9rem;
    font-weight: 700;
    letter-spacing: 2px;
    cursor: pointer;
    text-decoration: none;
    display: inline-block;
  }

  .door-btn.open-btn  { background: var(--green); color: #000; }
  .door-btn.close-btn { background: var(--red);   color: #fff; }

  /* Status bar */
  .status-bar {
    text-align: center;
    font-family: 'Share Tech Mono', monospace;
    font-size: 0.65rem;
    color: var(--dim);
    padding-top: 10px;
    border-top: 1px solid var(--border);
  }

  .dot {
    display: inline-block;
    width: 6px; height: 6px;
    border-radius: 50%;
    background: var(--green);
    margin-right: 5px;
    animation: blink 1.2s infinite;
  }

  @keyframes blink {
    0%,100% { opacity: 1; }
    50%      { opacity: 0.2; }
  }
</style>
</head>
<body>

<header>
  <h1>⚡ Smart Home</h1>
  <p>ESP32 Live Dashboard &nbsp;|&nbsp; Auto-refresh 3s</p>
  <div class="ip-badge">)rawhtml";

  html += WiFi.localIP().toString();

  html += R"rawhtml(</div>
</header>

<!-- SENSOR CARDS -->
<div class="grid">
)rawhtml";

  // Temperature
  html += "<div class='card'>";
  html += "<div class='card-label'>Temperature</div>";
  html += "<div class='card-value'>" + String(temperature, 1) + "</div>";
  html += "<div class='card-unit'>°C</div></div>";

  // Humidity
  html += "<div class='card'>";
  html += "<div class='card-label'>Humidity</div>";
  html += "<div class='card-value'>" + String(humidity, 0) + "</div>";
  html += "<div class='card-unit'>%</div></div>";

  // Gas
  String gasClass = gasValue > GAS_THRESHOLD ? "red" : "green";
  String gasCard  = gasValue > GAS_THRESHOLD ? "alert" : "ok";
  html += "<div class='card " + gasCard + "'>";
  html += "<div class='card-label'>Gas (MQ)</div>";
  html += "<div class='card-value " + gasClass + "'>" + String(gasValue) + "</div>";
  html += "<div class='card-unit'>" + String(gasValue > GAS_THRESHOLD ? "⚠ DANGER" : "SAFE") + "</div></div>";

  // Distance
  html += "<div class='card'>";
  html += "<div class='card-label'>Distance</div>";
  html += "<div class='card-value'>" + (distanceCm > 900 ? String("---") : String(distanceCm, 0)) + "</div>";
  html += "<div class='card-unit'>cm</div></div>";

  // Motion
  String motClass = motionDetected ? "red" : "green";
  html += "<div class='card " + String(motionDetected ? "alert" : "") + "'>";
  html += "<div class='card-label'>Motion</div>";
  html += "<div class='card-value " + motClass + "'>" + String(motionDetected ? "YES" : "NO") + "</div>";
  html += "<div class='card-unit'>PIR Sensor</div></div>";

  // Sound
  html += "<div class='card'>";
  html += "<div class='card-label'>Sound</div>";
  html += "<div class='card-value " + String(soundDetected ? "yellow" : "") + "'>" + String(soundDetected ? "YES" : "NO") + "</div>";
  html += "<div class='card-unit'>Microphone</div></div>";

  // Light
  html += "<div class='card'>";
  html += "<div class='card-label'>Light</div>";
  html += "<div class='card-value " + String(lightIsBright ? "yellow" : "") + "'>" + String(lightIsBright ? "BRIGHT" : "DARK") + "</div>";
  html += "<div class='card-unit'>LDR Sensor</div></div>";

  html += "</div>"; // end grid

  // RELAY CONTROLS
  html += "<div class='relay-section'>";
  html += "<h2>⚡ Relay Controls</h2>";
  html += "<div class='relay-grid'>";

  String r1Class = relay1State ? "on" : "off";
  html += "<a href='/relay?r=1&s=" + String(relay1State ? "0" : "1") + "' class='relay-btn " + r1Class + "'>";
  html += "<div class='relay-name'>RELAY 1</div>";
  html += "<div class='relay-state'>💡 " + String(relay1State ? "ON" : "OFF") + "</div></a>";

  String r2Class = relay2State ? "on" : "off";
  html += "<a href='/relay?r=2&s=" + String(relay2State ? "0" : "1") + "' class='relay-btn " + r2Class + "'>";
  html += "<div class='relay-name'>RELAY 2</div>";
  html += "<div class='relay-state'>🌀 " + String(relay2State ? "ON" : "OFF") + "</div></a>";

  String r3Class = relay3State ? "on" : "off";
  html += "<a href='/relay?r=3&s=" + String(relay3State ? "0" : "1") + "' class='relay-btn " + r3Class + "'>";
  html += "<div class='relay-name'>RELAY 3</div>";
  html += "<div class='relay-state'>🔌 " + String(relay3State ? "ON" : "OFF") + "</div></a>";

  html += "</div></div>"; // end relay

  // DOOR CONTROL
  html += "<div class='door-section'>";
  html += "<div class='door-info'>";
  html += "<h2>🚪 Door Control</h2>";
  String dColor = doorOpen ? "green" : "red";
  html += "<div class='door-state' style='color:var(--" + dColor + ")'>" + String(doorOpen ? "OPEN" : "CLOSED") + "</div>";
  html += "<div class='rfid-info'>Last Card: " + lastRFIDCard + " &nbsp;|&nbsp; " + lastRFIDStatus + "</div>";
  html += "</div>";
  if (!doorOpen) {
    html += "<a href='/door?s=open'  class='door-btn open-btn'>OPEN</a>";
  } else {
    html += "<a href='/door?s=close' class='door-btn close-btn'>CLOSE</a>";
  }
  html += "</div>";

  // STATUS BAR
  html += "<div class='status-bar'><span class='dot'></span>LIVE &nbsp;|&nbsp; ";
  html += "WiFi: " + String(WiFi.SSID()) + " &nbsp;|&nbsp; RSSI: " + String(WiFi.RSSI()) + " dBm</div>";

  // Auto-refresh
  html += "<script>setTimeout(()=>location.reload(), 3000);</script>";
  html += "</body></html>";

  return html;
}

// ════════════════════════════════════════════════════════════
//   WEB SERVER ROUTES
// ════════════════════════════════════════════════════════════
void handleRoot() {
  server.send(200, "text/html", buildDashboard());
}

void handleRelay() {
  if (server.hasArg("r") && server.hasArg("s")) {
    int relay  = server.arg("r").toInt();
    bool state = server.arg("s").toInt();
    if (relay == 1) { relay1State = state; digitalWrite(RELAY1_PIN, state ? HIGH : LOW); }
    if (relay == 2) { relay2State = state; digitalWrite(RELAY2_PIN, state ? HIGH : LOW); }
    if (relay == 3) { relay3State = state; digitalWrite(RELAY3_PIN, state ? HIGH : LOW); }
  }
  server.sendHeader("Location", "/");
  server.send(302, "text/plain", "");
}

void handleDoor() {
  if (server.hasArg("s")) {
    String action = server.arg("s");
    if (action == "open")  openDoor();
    if (action == "close") closeDoor();
  }
  server.sendHeader("Location", "/");
  server.send(302, "text/plain", "");
}

// JSON API for future use
void handleAPI() {
  String json = "{";
  json += "\"temp\":"    + String(temperature, 1) + ",";
  json += "\"hum\":"     + String(humidity, 0)    + ",";
  json += "\"gas\":"     + String(gasValue)        + ",";
  json += "\"dist\":"    + String(distanceCm, 1)   + ",";
  json += "\"motion\":"  + String(motionDetected)  + ",";
  json += "\"sound\":"   + String(soundDetected)   + ",";
  json += "\"light\":"   + String(lightIsBright)   + ",";
  json += "\"door\":"    + String(doorOpen)         + ",";
  json += "\"relay1\":"  + String(relay1State)      + ",";
  json += "\"relay2\":"  + String(relay2State)      + ",";
  json += "\"relay3\":"  + String(relay3State)      + "}";
  server.send(200, "application/json", json);
}

// ════════════════════════════════════════════════════════════
//   SETUP
// ════════════════════════════════════════════════════════════
void setup() {
  Serial.begin(115200);

  pinMode(RELAY1_PIN, OUTPUT); pinMode(RELAY2_PIN, OUTPUT);
  pinMode(RELAY3_PIN, OUTPUT); pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PIR_PIN,    INPUT);  pinMode(SOUND_PIN,  INPUT);
  pinMode(TRIG_PIN,   OUTPUT); pinMode(ECHO_PIN,   INPUT);
  pinMode(12, OUTPUT); digitalWrite(12, LOW);  // Strapping pin safety

  digitalWrite(RELAY1_PIN, relay1State ? HIGH : LOW);
  digitalWrite(RELAY2_PIN, LOW);
  digitalWrite(RELAY3_PIN, relay3State ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED failed!"); while (true);
  }
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);

  doorServo.attach(SERVO_PIN);
  doorServo.write(0);

  SPI.begin();
  rfid.PCD_Init();

  // WiFi Connect
  showOLEDStatus("Connecting WiFi...");
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500); Serial.print("."); attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    Serial.println("IP: " + WiFi.localIP().toString());
    showOLEDIP(WiFi.localIP().toString());
    buzzBeep(2, 100);
  } else {
    Serial.println("\nWiFi FAILED — running offline");
    showOLEDStatus("WiFi Failed!\nOffline mode");
  }

  // Web routes
  server.on("/",      handleRoot);
  server.on("/relay", handleRelay);
  server.on("/door",  handleDoor);
  server.on("/api",   handleAPI);
  server.begin();
  Serial.println("Web server started!");
}

// ════════════════════════════════════════════════════════════
//   LOOP
// ════════════════════════════════════════════════════════════
void loop() {
  server.handleClient();  // Handle web requests

  unsigned long now = millis();

  if (now - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = now;
    readAllSensors();
    applyAutomation();
  }

  checkRFID();

  if (now - lastPageSwitch >= PAGE_INTERVAL) {
    lastPageSwitch = now;
    oledPage++;
    if (oledPage > 6) oledPage = 1;
  }
  displayPage(oledPage);

  delay(10);
}

// ════════════════════════════════════════════════════════════
//   SENSORS
// ════════════════════════════════════════════════════════════
void readAllSensors() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) temperature = t;
  if (!isnan(h)) humidity    = h;
  gasValue      = analogRead(MQ_PIN);
  motionDetected = digitalRead(PIR_PIN);
  soundDetected  = digitalRead(SOUND_PIN);
  int ldrRaw    = analogRead(LDR_PIN);
  lightIsBright  = (ldrRaw < 2000);
  distanceCm     = readUltrasonic();
}

float readUltrasonic() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long dur = pulseIn(ECHO_PIN, HIGH, 30000);
  return dur == 0 ? 999 : dur * 0.034 / 2.0;
}

void applyAutomation() {
  if (gasValue > GAS_THRESHOLD) {
    digitalWrite(BUZZER_PIN, HIGH);
    relay2State = false;
    digitalWrite(RELAY2_PIN, LOW);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
  if (!lightIsBright) {
    relay1State = true;
    digitalWrite(RELAY1_PIN, HIGH);
  }
  if (distanceCm < DIST_THRESHOLD && distanceCm > 2) {
    if (!doorOpen) openDoor();
  } else {
    if (doorOpen && !rfidOK) closeDoor();
  }
}

// ════════════════════════════════════════════════════════════
//   RFID
// ════════════════════════════════════════════════════════════
void checkRFID() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial())   return;

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uid += ":";
  }
  uid.toUpperCase();
  lastRFIDCard = uid;

  bool match = (rfid.uid.size == authorizedUIDLen);
  if (match) {
    for (byte i = 0; i < authorizedUIDLen; i++) {
      if (rfid.uid.uidByte[i] != authorizedUID[i]) { match = false; break; }
    }
  }

  if (match) {
    rfidOK = true;
    lastRFIDStatus = "✓ ACCESS OK";
    buzzBeep(1, 100);
    openDoor();
    delay(3000);
    closeDoor();
    rfidOK = false;
  } else {
    rfidOK = false;
    lastRFIDStatus = "✗ DENIED";
    buzzBeep(3, 200);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

// ════════════════════════════════════════════════════════════
//   SERVO DOOR
// ════════════════════════════════════════════════════════════
void openDoor()  { doorOpen = true;  doorServo.write(90); Serial.println("Door OPEN"); }
void closeDoor() { doorOpen = false; doorServo.write(0);  Serial.println("Door CLOSED"); }

// ════════════════════════════════════════════════════════════
//   BUZZER
// ════════════════════════════════════════════════════════════
void buzzBeep(int times, int ms) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delay(ms);
    digitalWrite(BUZZER_PIN, LOW);  delay(100);
  }
}

// ════════════════════════════════════════════════════════════
//   OLED
// ════════════════════════════════════════════════════════════
void showOLEDStatus(String msg) {
  oled.clearDisplay(); oled.setCursor(0, 0);
  oled.setTextSize(1); oled.println(msg);
  oled.display();
}

void showOLEDIP(String ip) {
  oled.clearDisplay();
  oled.setCursor(0, 0); oled.setTextSize(1);
  oled.println("WiFi Connected!");
  oled.println("Open browser:");
  oled.setTextSize(1);
  oled.println(ip);
  oled.display();
  delay(3000);
}

void displayPage(int page) {
  oled.clearDisplay(); oled.setCursor(0, 0);
  switch (page) {
    case 1:
      oled.setTextSize(2); oled.println("SMART HOME");
      oled.setTextSize(1);
      oled.printf("Temp : %.1f C\n", temperature);
      oled.printf("Hum  : %.0f %%\n", humidity);
      break;
    case 2:
      oled.println("--- GAS ---");
      oled.printf("Gas  : %d\n", gasValue);
      oled.println(gasValue > GAS_THRESHOLD ? "!! DANGER !!" : "SAFE");
      break;
    case 3:
      oled.println("-- MOTION --");
      oled.printf("Motion : %s\n", motionDetected ? "YES" : "NO");
      oled.printf("Sound  : %s\n", soundDetected  ? "YES" : "NO");
      break;
    case 4:
      oled.println("-- ENVIRON --");
      oled.printf("Light : %s\n", lightIsBright ? "BRIGHT" : "DARK");
      oled.printf("Dist  : %.0f cm\n", distanceCm);
      break;
    case 5:
      oled.println("-- DOOR --");
      oled.printf("Door  : %s\n", doorOpen ? "OPEN" : "CLOSED");
      oled.printf("RFID  : %s\n", lastRFIDStatus.c_str());
      break;
    case 6:
      oled.println("-- WiFi --");
      oled.setTextSize(1);
      if (WiFi.status() == WL_CONNECTED) {
        oled.println(WiFi.localIP().toString());
        oled.printf("RSSI: %d dBm\n", WiFi.RSSI());
      } else {
        oled.println("Not connected");
      }
      break;
  }
  oled.display();
}
