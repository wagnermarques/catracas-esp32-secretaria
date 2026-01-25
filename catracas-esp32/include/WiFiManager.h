#ifndef WIFIMANAGER_H
#define WIFIMANAGER_H

#include <WiFi.h>

class WiFiManager {
  private:
    const char* ssid;
    const char* password;
    int maxAttempts;
    
  public:
    WiFiManager(const char* ssid, const char* password, int maxAttempts = 40);
    bool connect();
    void disconnect();
    bool isConnected();
    String getIPAddress();
    int getSignalStrength();
    void printStatus();
};

#endif