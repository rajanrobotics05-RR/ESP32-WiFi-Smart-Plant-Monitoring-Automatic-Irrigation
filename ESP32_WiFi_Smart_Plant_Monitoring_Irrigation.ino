
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// ---------------- Wi-Fi Access Point ----------------
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// ---------------- GPIO Connections ----------------
#define SOIL_PIN 34
#define DHT_PIN  4
#define RELAY_PIN 26

#define DHT_TYPE DHT22

// ---------------- Relay Configuration ----------------
// Set true for an active-LOW relay module.
// Set false for an active-HIGH relay module.
const bool RELAY_ACTIVE_LOW = true;

DHT dht(DHT_PIN, DHT_TYPE);
WebServer server(80);

// ---------------- Soil Calibration ----------------
// Replace these with readings from YOUR sensor.
// DRY_RAW = reading in dry soil.
// WET_RAW = reading in suitably moist soil.
int DRY_RAW = 3000;
int WET_RAW = 1400;

// ---------------- Irrigation Settings ----------------
int moistureThreshold = 35;

// Hysteresis prevents rapid relay switching.
// Pump starts below threshold and stops at threshold + 5%.
const int HYSTERESIS = 5;

// Maximum continuous pump runtime: 10 seconds.
const unsigned long MAX_PUMP_RUNTIME = 10000;

// Minimum pause after a pump run: 5 seconds.
const unsigned long PUMP_COOLDOWN = 5000;

// ---------------- Sensor Data ----------------
int soilRaw = 0;
int soilPercent = 0;

float temperature = NAN;
float humidity = NAN;

bool dhtValid = false;
bool soilValid = false;

// ---------------- Pump Control ----------------
bool automaticMode = true;
bool pumpOn = false;

unsigned long pumpStartTime = 0;
unsigned long lastPumpStopTime = 0;

bool cooldownActive = false;
String pumpMessage = "Pump OFF";

// ---------------- Timing ----------------
unsigned long lastSensorRead = 0;
const unsigned long SENSOR_INTERVAL = 2000;

// ---------------- Dashboard ----------------
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Smart Irrigation</title>

<style>
body {
  margin:0;
  padding:15px;
  background:#101820;
  color:white;
  font-family:Arial,sans-serif;
  text-align:center;
}
.container {
  max-width:500px;
  margin:auto;
}
.header,.card {
  background:#1e2b38;
  padding:17px;
  margin:13px 0;
  border-radius:14px;
}
h2 {color:#ff4545;}
.grid {
  display:grid;
  grid-template-columns:1fr 1fr;
  gap:12px;
}
.value {
  font-size:30px;
  color:#42d9ff;
  font-weight:bold;
  margin:12px 0;
}
.unit {
  color:#b8c8d8;
  font-size:13px;
}
button {
  padding:12px 18px;
  margin:5px;
  border:0;
  border-radius:8px;
  color:white;
  background:#1769aa;
  font-size:15px;
}
.green {background:#16834a;}
.red {background:#c52c2c;}
input[type=range] {width:90%;}
.status {
  padding:12px;
  background:#176b45;
  border-radius:8px;
}
.warning {background:#a52a2a;}
.footer {
  color:#aaa;
  font-size:13px;
  margin-top:20px;
}
@media(max-width:350px) {
  .grid {grid-template-columns:1fr;}
}
</style>
</head>

<body>
<div class="container">

<div class="header">
<h2>RAJAN ROBOTICS</h2>
<h3>Smart Plant Monitoring</h3>
<p class="unit">ESP32 Wi-Fi Automatic Irrigation</p>
</div>

<div class="grid">

<div class="card">
<h3>Soil Moisture</h3>
<div class="value" id="soil">--</div>
<div class="unit">Calibrated %</div>
</div>

<div class="card">
<h3>Temperature</h3>
<div class="value" id="temp">--</div>
<div class="unit">°C</div>
</div>

<div class="card">
<h3>Humidity</h3>
<div class="value" id="humidity">--</div>
<div class="unit">%</div>
</div>

<div class="card">
<h3>Raw ADC</h3>
<div class="value" id="raw">--</div>
<div class="unit">0–4095</div>
</div>

</div>

<div class="card">
<h3>Operating Mode</h3>
<button class="green" onclick="setMode('auto')">
AUTO MODE
</button>
<button onclick="setMode('manual')">
MANUAL MODE
</button>
<p id="mode">--</p>
</div>

<div class="card">
<h3>Manual Pump Control</h3>
<button class="green" onclick="setPump('on')">PUMP ON</button>
<button class="red" onclick="setPump('off')">PUMP OFF</button>
<p class="unit">Manual commands are accepted only in MANUAL mode.</p>
</div>

<div class="card">
<h3>Automatic Irrigation Threshold</h3>
<input type="range" id="threshold"
min="10" max="80" value="35"
oninput="showThreshold()">
<p>Start threshold: <b id="thresholdValue">35%</b></p>
<button onclick="updateThreshold()">UPDATE</button>
<p class="unit">Pump stops at threshold + 5%.</p>
</div>

<div class="card">
<h3>Pump Status</h3>
<div class="status" id="pumpStatus">--</div>
<p id="message">--</p>
</div>

<div class="footer">
Vision to Reality<br>
Rajan Robotics
</div>

</div>

<script>
async function request(url) {
  const response = await fetch(url);
  if (!response.ok) {
    throw new Error(await response.text());
  }
  return response.text();
}

function showThreshold() {
  document.getElementById('thresholdValue').innerText =
    document.getElementById('threshold').value + '%';
}

async function setMode(mode) {
  try {
    await request('/mode?value=' + mode);
    updateData();
  } catch(e) {
    alert(e.message);
  }
}

async function setPump(state) {
  try {
    await request('/pump?state=' + state);
    updateData();
  } catch(e) {
    alert(e.message);
  }
}

async function updateThreshold() {
  try {
    const value = document.getElementById('threshold').value;
    await request('/threshold?value=' + value);
    updateData();
  } catch(e) {
    alert(e.message);
  }
}

async function updateData() {
  try {
    const response = await fetch('/data');
    if (!response.ok) throw new Error();

    const d = await response.json();

    document.getElementById('soil').innerText =
      d.soilValid ? d.soil + '%' : 'ERROR';

    document.getElementById('raw').innerText = d.raw;

    document.getElementById('temp').innerText =
      d.dhtValid ? d.temperature.toFixed(1) : '--';

    document.getElementById('humidity').innerText =
      d.dhtValid ? d.humidity.toFixed(1) : '--';

    document.getElementById('mode').innerText =
      d.auto ? 'AUTO MODE' : 'MANUAL MODE';

    document.getElementById('threshold').value =
      d.threshold;

    document.getElementById('thresholdValue').innerText =
      d.threshold + '%';

    const status = document.getElementById('pumpStatus');

    status.innerText = d.pump ? 'PUMP ON' : 'PUMP OFF';
    status.className = d.pump ? 'status warning' : 'status';

    document.getElementById('message').innerText =
      d.message;

  } catch(e) {
    document.getElementById('pumpStatus').innerText =
      'Dashboard connection error';
  }
}

updateData();
setInterval(updateData, 2000);
</script>
</body>
</html>
)rawliteral";

// ---------------- Relay Output ----------------
void setPumpOutput(bool state) {

  pumpOn = state;

  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, state ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PIN, state ? HIGH : LOW);
  }
}

// ---------------- Stop Pump ----------------
void stopPump(String reason) {

  if (pumpOn) {
    setPumpOutput(false);
    lastPumpStopTime = millis();
    cooldownActive = true;
  }

  pumpMessage = reason;
}

// ---------------- Soil Moisture Conversion ----------------
void readSoilSensor() {

  const int samples = 20;
  uint32_t total = 0;

  for (int i = 0; i < samples; i++) {
    total += analogRead(SOIL_PIN);
    delay(3);
  }

  soilRaw = total / samples;

  // Basic sensor disconnection / invalid-range check.
  soilValid = (soilRaw > 20 && soilRaw < 4075);

  if (soilValid && DRY_RAW != WET_RAW) {

    soilPercent = map(
      soilRaw,
      DRY_RAW,
      WET_RAW,
      0,
      100
    );

    soilPercent = constrain(soilPercent, 0, 100);

  } else {
    soilPercent = 0;
  }
}

// ---------------- DHT22 Reading ----------------
void readDHTSensor() {

  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t) && !isnan(h) &&
      t >= -40 && t <= 80 &&
      h >= 0 && h <= 100) {

    temperature = t;
    humidity = h;
    dhtValid = true;

  } else {
    dhtValid = false;
  }
}

// ---------------- Read All Sensors ----------------
void readSensors() {

  readSoilSensor();
  readDHTSensor();

  Serial.println("------------------------");

  Serial.print("Soil raw: ");
  Serial.println(soilRaw);

  Serial.print("Soil moisture: ");

  if (soilValid) {
    Serial.print(soilPercent);
    Serial.println("%");
  } else {
    Serial.println("Sensor error");
  }

  if (dhtValid) {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println("%");
  } else {
    Serial.println("DHT22 reading error");
  }
}

// ---------------- Irrigation Logic ----------------
void controlIrrigation() {

  // Invalid soil sensor: fail safe by stopping pump.
  if (!soilValid) {
    stopPump("Soil sensor error - pump disabled");
    return;
  }

  // Automatic mode.
  if (automaticMode) {

    if (!pumpOn &&
        soilPercent < moistureThreshold) {

      if (!cooldownActive ||
          millis() - lastPumpStopTime >= PUMP_COOLDOWN) {

        setPumpOutput(true);
        pumpStartTime = millis();
        pumpMessage = "Automatic irrigation started";
      }
    }

    // Stop at threshold + hysteresis.
    if (pumpOn &&
        soilPercent >= moistureThreshold + HYSTERESIS) {

      stopPump("Target moisture reached");
    }
  }

  // Runtime safety applies in both modes.
  if (pumpOn &&
      millis() - pumpStartTime >= MAX_PUMP_RUNTIME) {

    stopPump("Safety timeout - pump stopped");
  }

  if (cooldownActive &&
      millis() - lastPumpStopTime >= PUMP_COOLDOWN) {

    cooldownActive = false;
  }
}

// ---------------- Dashboard ----------------
void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

// ---------------- Sensor Data API ----------------
void handleData() {

  String json = "{";

  json += "\"raw\":";
  json += String(soilRaw);

  json += ",\"soil\":";
  json += String(soilPercent);

  json += ",\"soilValid\":";
  json += soilValid ? "true" : "false";

  json += ",\"temperature\":";
  json += isnan(temperature) ? "0" : String(temperature, 1);

  json += ",\"humidity\":";
  json += isnan(humidity) ? "0" : String(humidity, 1);

  json += ",\"dhtValid\":";
  json += dhtValid ? "true" : "false";

  json += ",\"auto\":";
  json += automaticMode ? "true" : "false";

  json += ",\"pump\":";
  json += pumpOn ? "true" : "false";

  json += ",\"threshold\":";
  json += String(moistureThreshold);

  json += ",\"message\":\"";
  json += pumpMessage;
  json += "\"}";

  server.send(200, "application/json", json);
}

// ---------------- Mode API ----------------
void handleMode() {

  if (!server.hasArg("value")) {
    server.send(400, "text/plain", "Missing mode");
    return;
  }

  String value = server.arg("value");

  if (value == "auto") {

    automaticMode = true;
    pumpMessage = "Automatic mode selected";

  } else if (value == "manual") {

    automaticMode = false;
    stopPump("Manual mode selected - pump OFF");

  } else {

    server.send(400, "text/plain", "Invalid mode");
    return;
  }

  server.send(200, "text/plain", "Mode updated");
}

// ---------------- Manual Pump API ----------------
void handlePump() {

  if (automaticMode) {
    server.send(
      409,
      "text/plain",
      "Select MANUAL mode first"
    );
    return;
  }

  if (!server.hasArg("state")) {
    server.send(400, "text/plain", "Missing state");
    return;
  }

  String state = server.arg("state");

  if (state == "on") {

    if (!soilValid) {
      server.send(
        409,
        "text/plain",
        "Soil sensor error - pump disabled"
      );
      return;
    }

    if (cooldownActive &&
        millis() - lastPumpStopTime < PUMP_COOLDOWN) {

      server.send(
        409,
        "text/plain",
        "Pump cooldown active"
      );
      return;
    }

    if (!pumpOn) {
      setPumpOutput(true);
      pumpStartTime = millis();
    }

    pumpMessage = "Manual pump operation";

  } else if (state == "off") {

    stopPump("Manual pump stop");

  } else {

    server.send(400, "text/plain", "Invalid pump state");
    return;
  }

  server.send(200, "text/plain", "Pump command accepted");
}

// ---------------- Threshold API ----------------
void handleThreshold() {

  if (!server.hasArg("value")) {
    server.send(400, "text/plain", "Missing threshold");
    return;
  }

  int value = server.arg("value").toInt();

  if (value < 10 || value > 80) {
    server.send(400, "text/plain", "Threshold must be 10-80");
    return;
  }

  moistureThreshold = value;

  server.send(200, "text/plain", "Threshold updated");
}

// ---------------- Setup ----------------
void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("ESP32 Smart Plant Monitoring and Irrigation");

  // Set relay OFF before starting Wi-Fi or sensors.
  digitalWrite(
    RELAY_PIN,
    RELAY_ACTIVE_LOW ? HIGH : LOW
  );

  pinMode(RELAY_PIN, OUTPUT);

  setPumpOutput(false);

  analogReadResolution(12);
  analogSetPinAttenuation(SOIL_PIN, ADC_11db);

  dht.begin();

  // Start Wi-Fi Access Point.
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("Wi-Fi Access Point Started");

  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());

  // Initial sensor readings.
  readSensors();

  // Web server routes.
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.on("/mode", handleMode);
  server.on("/pump", handlePump);
  server.on("/threshold", handleThreshold);

  server.begin();

  Serial.println("Web server started");
}

// ---------------- Main Loop ----------------
void loop() {

  server.handleClient();

  if (millis() - lastSensorRead >= SENSOR_INTERVAL) {

    lastSensorRead = millis();

    readSensors();
    controlIrrigation();
  }

  // Enforce timeout even between sensor updates.
  if (pumpOn &&
      millis() - pumpStartTime >= MAX_PUMP_RUNTIME) {

    stopPump("Safety timeout - pump stopped");
  }
}
