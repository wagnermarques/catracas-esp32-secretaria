#include <WiFi.h>
#include "WiFiManager.h"

WiFiManager::WiFiManager(const char* ssid, const char* password, int maxAttempts) {
  this->ssid = ssid;
  this->password = password;
  this->maxAttempts = maxAttempts;
}

bool WiFiManager::connect() {
  Serial.println("\n=== WiFi Manager ===");
  Serial.print("Connecting to: ");
  Serial.println(ssid);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < maxAttempts) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  Serial.println();
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("✓ WiFi Connected!");
    printStatus();
    return true;
  } else {
    Serial.println("✗ WiFi Connection failed!");
    Serial.print("Status Code: ");
    Serial.println(WiFi.status());
    
    switch(WiFi.status()) {
      case WL_NO_SSID_AVAIL:
        Serial.println("Error: Network not found");
        break;
      case WL_CONNECT_FAILED:
        Serial.println("Error: Wrong password");
        break;
      case WL_DISCONNECTED:
        Serial.println("Error: Check if WiFi is 2.4GHz");
        break;
    }
    return false;
  }
}

void WiFiManager::disconnect() {
  WiFi.disconnect();
  Serial.println("WiFi disconnected");
}

bool WiFiManager::isConnected() {
  return WiFi.status() == WL_CONNECTED;
}

String WiFiManager::getIPAddress() {
  return WiFi.localIP().toString();
}

int WiFiManager::getSignalStrength() {
  return WiFi.RSSI();
}

void WiFiManager::printStatus() {
  Serial.print("IP Address: ");
  Serial.println(getIPAddress());
  Serial.print("Signal: ");
  Serial.print(getSignalStrength());
  Serial.println(" dBm");
  Serial.print("MAC Address: ");
  Serial.println(WiFi.macAddress());
}