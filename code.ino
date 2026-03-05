#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <TinyGPS++.h>
#include <SoftwareSerial.h>

// Wi-Fi credentials
const char* ssid = "YourWiFiSSID";
const char* password = "YourWiFiPassword";

TinyGPSPlus gps;
SoftwareSerial mygps(D2, D1);  // GPS Tx - NodeMCU D2, GPS Rx - NodeMCU D1
ESP8266WebServer server(80);   // Web server on port 80

// Variables to store GPS data
float latitude = 0.0, longitude = 0.0;

void setup() {
  Serial.begin(9600);
  mygps.begin(9600);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting...");
  }
  Serial.println("Connected! IP: " + WiFi.localIP().toString());

  // Define the API endpoint
  server.on("/gps", []() {
    String response = "{ \"latitude\": " + String(latitude, 6) +
                      ", \"longitude\": " + String(longitude, 6) + " }";
    server.send(200, "application/json", response);
  });

  server.begin();
}

void loop() {
  while (mygps.available() > 0) {
    gps.encode(mygps.read());
  }

  if (gps.location.isUpdated()) {  // Update only when new data is available
    latitude = gps.location.lat();
    longitude = gps.location.lng();
    Serial.print("Latitude: ");
    Serial.print(latitude, 6);
    Serial.print(" Longitude: ");
    Serial.println(longitude, 6);
  }

  server.handleClient();  // Handle web requests
}
