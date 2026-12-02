#include <Arduino.h>
#include <WiFi.h>

// Wi-Fi credentials
// Note: In Wokwi simulation, use SSID "Wokwi-GUEST" and empty password "".
// For a physical router, replace with your router's SSID, password, and matching subnet IPs.
const char* wifiSsid = "Wokwi-GUEST";
const char* wifiPassword = "";

// Static IP network configuration (must match your target network's subnet)
IPAddress staticIP(10, 10, 0, 200);
IPAddress gatewayIP(10, 10, 0, 1);
IPAddress subnetMask(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4); // Optional secondary DNS

void printNetworkConfig() {
  Serial.println("Network Configuration:");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());
  Serial.print("Subnet Mask: ");
  Serial.println(WiFi.subnetMask());
  Serial.print("Primary DNS: ");
  Serial.println(WiFi.dnsIP(0));
  Serial.print("Secondary DNS: ");
  Serial.println(WiFi.dnsIP(1));
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 Static IP Wi-Fi Configuration");

  // 1. Set ESP32 to Station (STA) mode
  WiFi.mode(WIFI_STA);

  // 2. Configure static IP BEFORE calling WiFi.begin()
  if (!WiFi.config(staticIP, gatewayIP, subnetMask, primaryDNS, secondaryDNS)) {
    Serial.println("Failed to configure Static IP!");
  }

  // 3. Connect to Wi-Fi network
  Serial.print("Connecting to WiFi");
  WiFi.begin(wifiSsid, wifiPassword);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // 4. Display connection status and network details
  Serial.println();
  Serial.println("WiFi Connected Successfully!");
  printNetworkConfig();
}

void loop() {
  // Nothing required in loop for this assignment
}