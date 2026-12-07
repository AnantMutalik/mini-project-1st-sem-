#include <WiFi.h>
#include <WebServer.h>

// ==========================================
// Wi-Fi
// ==========================================

const char* ssid = "CMF by Nothing Phone 2 Pro_7002";
const char* password = "anant2008";

// ==========================================
// SENSOR PINS
// ==========================================

const int PH_PIN = 34;
const int TURBIDITY_PIN = 35;

// ==========================================
// pH CALIBRATION
// ==========================================

const float PH7_VOLTAGE = 2.087;

// ==========================================
// WEB SERVER
// ==========================================

WebServer server(80);


// ==========================================
// WEBPAGE
// ==========================================

void handleRoot() {

  // Read pH
  int phADC = analogRead(PH_PIN);

  float phVoltage =
    (phADC / 4095.0) * 3.3;

  float pH =
    7.0 + ((PH7_VOLTAGE - phVoltage) / 0.05916);


  // Read turbidity
  int turbidityADC =
    analogRead(TURBIDITY_PIN);

  float turbidityVoltage =
    (turbidityADC / 4095.0) * 3.3;


  // Create webpage
  String html = "";

  html += "<!DOCTYPE html>";
  html += "<html>";

  html += "<head>";

  html += "<meta name='viewport' ";
  html += "content='width=device-width, initial-scale=1'>";

  html += "<meta http-equiv='refresh' content='3'>";

  html += "<title>IoT Water Quality Monitor</title>";

  html += "<style>";

  html += "body {";
  html += "font-family: Arial;";
  html += "background:#eef5f9;";
  html += "text-align:center;";
  html += "padding:30px;";
  html += "}";

  html += "h1 {";
  html += "color:#123;";
  html += "}";

  html += ".card {";
  html += "background:white;";
  html += "max-width:450px;";
  html += "margin:25px auto;";
  html += "padding:30px;";
  html += "border-radius:18px;";
  html += "box-shadow:0 5px 15px rgba(0,0,0,0.15);";
  html += "}";

  html += ".value {";
  html += "font-size:45px;";
  html += "font-weight:bold;";
  html += "color:#087f5b;";
  html += "}";

  html += ".unit {";
  html += "font-size:18px;";
  html += "color:#555;";
  html += "}";

  html += ".status {";
  html += "color:#087f5b;";
  html += "font-weight:bold;";
  html += "}";

  html += "</style>";

  html += "</head>";

  html += "<body>";

  html += "<h1>IoT Water Quality Monitor</h1>";


  // ======================================
  // pH
  // ======================================

  html += "<div class='card'>";

  html += "<h2>pH Level</h2>";

  html += "<div class='value'>";
  html += String(pH, 2);
  html += "</div>";

  html += "<div class='unit'>";
  html += "pH";
  html += "</div>";

  html += "</div>";


  // ======================================
  // TURBIDITY
  // ======================================

  html += "<div class='card'>";

  html += "<h2>Turbidity Sensor</h2>";

  html += "<div class='value'>";
  html += String(turbidityVoltage, 3);
  html += "</div>";

  html += "<div class='unit'>";
  html += "Sensor Output Voltage";
  html += "</div>";

  html += "</div>";


  // ======================================
  // STATUS
  // ======================================

  html += "<div class='card'>";

  html += "<h2>System Status</h2>";

  html += "<div class='status'>";
  html += "ESP32 ONLINE";
  html += "</div>";

  html += "<p>Sensor readings are updating automatically.</p>";

  html += "</div>";


  html += "<p>ESP32 IoT Water Quality Monitoring System</p>";

  html += "</body>";

  html += "</html>";


  server.send(200, "text/html", html);
}


// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("   WATER QUALITY MONITOR");
  Serial.println("================================");

  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");
  }

  Serial.println();

  Serial.println("Wi-Fi connected!");

  Serial.print("ESP32 IP address: ");

  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);

  server.begin();

  Serial.println("Web server started!");
}


// ==========================================
// LOOP
// ==========================================

void loop() {

  // Read pH
  int phADC = analogRead(PH_PIN);

  float phVoltage =
    (phADC / 4095.0) * 3.3;

  float pH =
    7.0 + ((PH7_VOLTAGE - phVoltage) / 0.05916);


  // Read turbidity
  int turbidityADC =
    analogRead(TURBIDITY_PIN);

  float turbidityVoltage =
    (turbidityADC / 4095.0) * 3.3;


  // Serial Monitor
  Serial.println("--------------------------------");

  Serial.print("pH ADC: ");
  Serial.println(phADC);

  Serial.print("pH Voltage: ");
  Serial.print(phVoltage, 3);
  Serial.println(" V");

  Serial.print("Estimated pH: ");
  Serial.println(pH, 2);

  Serial.print("Turbidity ADC: ");
  Serial.println(turbidityADC);

  Serial.print("Turbidity Voltage: ");
  Serial.print(turbidityVoltage, 3);
  Serial.println(" V");

  Serial.println("--------------------------------");


  // Web server
  server.handleClient();

  delay(2000);
}