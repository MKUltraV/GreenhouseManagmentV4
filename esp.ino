#include <WiFi.h>
#include <WebServer.h>

// Replace with your network credentials
const char* ssid = "TEST";
const char* password = "TEST";

// Create a web server on port 80
WebServer server(80);

// Variables to store sensor data
String currentLight = "0";
String highestLight = "0";
String lowestLight = "0";
String currentTemp = "0";
String highestTemp = "0";
String lowestTemp = "0";
String humidity = "0";
String highestHumid = "0";
String lowestHumid = "0";
String lastUpdate = "Never";

// Function to parse incoming data
void parseData(String data) {
  // Remove extra whitespace
  data.trim();
  
  // Check if line contains data we want
  if (data.indexOf("Light:") >= 0 && data.indexOf("TOP") < 0 && data.indexOf("LOW") < 0) {
    currentLight = extractValue(data, "Light:");
  }
  else if (data.indexOf("TOP Light:") >= 0) {
    highestLight = extractValue(data, "TOP Light:");
  }
  else if (data.indexOf("LOW Light:") >= 0) {
    lowestLight = extractValue(data, "LOW Light:");
  }
  else if (data.indexOf("Temperature:") >= 0 && data.indexOf("TOP") < 0 && data.indexOf("LOW") < 0) {
    currentTemp = extractValue(data, "Temperature:");
  }
  else if (data.indexOf("TOP Temperature:") >= 0) {
    highestTemp = extractValue(data, "TOP Temperature:");
  }
  else if (data.indexOf("LOW Temperature:") >= 0) {
    lowestTemp = extractValue(data, "LOW Temperature:");
  }
  else if (data.indexOf("Humidity:") >= 0 && data.indexOf("TOP") < 0 && data.indexOf("LOW") < 0) {
    humidity = extractValue(data, "Humidity:");
    lastUpdate = String(millis() / 1000) + " seconds ago";
  }
  else if (data.indexOf("TOP Humidity:") >= 0) {
    highestHumid = extractValue(data, "TOP Humidity:");
  }
  else if (data.indexOf("LOW Humidity:") >= 0) {
    lowestHumid = extractValue(data, "LOW Humidity:");
  }
}

// Helper function to extract value after a label
String extractValue(String data, String label) {
  int startIndex = data.indexOf(label);
  if (startIndex >= 0) {
    startIndex += label.length();
    String value = data.substring(startIndex);
    value.trim();
    return value;
  }
  return "N/A";
}

// Handler for root page
void handleRoot() {
  String html = "<!DOCTYPE html><html><head>"
                "<meta http-equiv='refresh' content='2'>"
                "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
                "<title>Environmental Monitor</title>"
                "<style>"
                "body { font-family: Arial, sans-serif; margin: 20px; background: #f0f0f0; }"
                ".container { max-width: 800px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }"
                "h1 { color: #333; text-align: center; margin-bottom: 30px; }"
                ".sensor-group { margin-bottom: 30px; padding: 15px; background: #f9f9f9; border-radius: 8px; }"
                ".sensor-group h2 { color: #0066cc; margin-top: 0; font-size: 1.3em; border-bottom: 2px solid #0066cc; padding-bottom: 5px; }"
                ".data-row { display: flex; justify-content: space-between; padding: 10px 0; border-bottom: 1px solid #ddd; }"
                ".data-row:last-child { border-bottom: none; }"
                ".label { font-weight: bold; color: #555; }"
                ".value { color: #333; font-size: 1.1em; }"
                ".current { background: #e3f2fd; padding: 15px; border-radius: 5px; margin-bottom: 10px; }"
                ".current .value { font-size: 1.5em; color: #0066cc; font-weight: bold; }"
                ".high { color: #d32f2f !important; }"
                ".low { color: #1976d2 !important; }"
                ".update { text-align: center; color: #888; margin-top: 20px; font-size: 0.9em; }"
                "@media (max-width: 600px) { .container { padding: 10px; } }"
                "</style>"
                "</head><body>"
                "<div class='container'>"
                "<h1> Environmental Monitor</h1>"
                
                "<div class='sensor-group'>"
                "<h2> Light Sensor</h2>"
                "<div class='current'>"
                "<div class='data-row'>"
                "<span class='label'>Current Light:</span>"
                "<span class='value'>" + currentLight + "</span>"
                "</div></div>"
                "<div class='data-row'>"
                "<span class='label'>Highest:</span>"
                "<span class='value high'>" + highestLight + "</span>"
                "</div>"
                "<div class='data-row'>"
                "<span class='label'>Lowest:</span>"
                "<span class='value low'>" + lowestLight + "</span>"
                "</div>"
                "</div>"
                
                "<div class='sensor-group'>"
                "<h2> Temperature</h2>"
                "<div class='current'>"
                "<div class='data-row'>"
                "<span class='label'>Current Temperature:</span>"
                "<span class='value'>" + currentTemp + " C</span>"
                "</div></div>"
                "<div class='data-row'>"
                "<span class='label'>Highest:</span>"
                "<span class='value high'>" + highestTemp + " C</span>"
                "</div>"
                "<div class='data-row'>"
                "<span class='label'>Lowest:</span>"
                "<span class='value low'>" + lowestTemp + " C</span>"
                "</div>"
                "</div>"
                
                "<div class='sensor-group'>"
                "<h2> Humidity</h2>"
                "<div class='current'>"
                "<div class='data-row'>"
                "<span class='label'>Current Humidity:</span>"
                "<span class='value'>" + humidity + " %</span>"
                "</div></div>"
                "<div class='data-row'>"
                "<span class='label'>Highest:</span>"
                "<span class='value high'>" + highestHumid + " %</span>"
                "</div>"
                "<div class='data-row'>"
                "<span class='label'>Lowest:</span>"
                "<span class='value low'>" + lowestHumid + " %</span>"
                "</div>"
                "</div>"
                
                "<div class='update'>Last Update: " + lastUpdate + "</div>"
                "<div class='update'>ESP32 IP: " + WiFi.localIP().toString() + "</div>"
                "</div>"
                "</body></html>";
  
  server.send(200, "text/html", html);
}

// Handler for JSON API endpoint
void handleAPI() {
  String json = "{"
                "\"light\":{\"current\":" + currentLight + ",\"high\":" + highestLight + ",\"low\":" + lowestLight + "},"
                "\"temperature\":{\"current\":" + currentTemp + ",\"high\":" + highestTemp + ",\"low\":" + lowestTemp + "},"
                "\"humidity\":{\"current\":" + humidity + ",\"high\":" + highestHumid + ",\"low\":" + lowestHumid + "}"
                "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600, SERIAL_8N1, 20, 21);
  delay(1000);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Define routes
  server.on("/", handleRoot);
  server.on("/api", handleAPI);

  // Start server
  server.begin();
  Serial.println("Web server started!");
}

void loop() {
  // Read data from Arduino
  if (Serial1.available()) {
    String data = Serial1.readStringUntil('\n');
    Serial.println(data); // Debug: print to USB serial
    parseData(data);
  }
  
  // Handle web requests
  server.handleClient();
}