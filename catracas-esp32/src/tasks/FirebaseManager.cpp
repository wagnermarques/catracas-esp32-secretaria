#include <Arduino.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include "tasks/FirebaseManager.h"

#define FIREBASE_PROJECT_ID "catracase211"

FirebaseManager::FirebaseManager() {
  // Constructor
}

void FirebaseManager::init() {
  // Load and parse Firebase key from SPIFFS
  File file = SPIFFS.open("/firebase-key.json", "r");
  if (file) {
    String key = "";
    while (file.available()) {
      key += (char)file.read();
    }
    file.close();
    
    // Parse JSON
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, key);
    if (error) {
      Serial.println("[FirebaseManager] JSON parse failed: " + String(error.c_str()));
      return;
    }
    
    // Set config
    config.service_account.data.client_email = doc["client_email"].as<String>();
    config.service_account.data.project_id = doc["project_id"].as<String>();
    config.service_account.data.private_key = doc["private_key"].as<String>();
    config.api_key = ""; // Not needed for service account
    
    Firebase.begin(&config, &auth);
    Firebase.reconnectWiFi(true);
    
    Serial.println("[FirebaseManager] Initialized with parsed credentials");
  } else {
    Serial.println("[FirebaseManager] Failed to load Firebase key");
  }
}

bool FirebaseManager::sendLogToFirestore(const String& logLine) {
  // Parse logLine: [timestamp] message false
  // e.g., [15:30:45] Access Granted: 96:9F:D2:5F false
  
  int bracketStart = logLine.indexOf('[');
  int bracketEnd = logLine.indexOf(']');
  if (bracketStart == -1 || bracketEnd == -1) return false;
  
  String timestamp = logLine.substring(bracketStart + 1, bracketEnd);
  
  String rest = logLine.substring(bracketEnd + 2);
  int lastSpace = rest.lastIndexOf(' ');
  if (lastSpace == -1) return false;
  
  String sent = rest.substring(lastSpace + 1);
  String message = rest.substring(0, lastSpace);
  
  // Parse message: "Access Granted: 96:9F:D2:5F"
  int colon = message.indexOf(':');
  if (colon == -1) return false;
  
  String event = message.substring(7, colon); // "Granted" or "Denied"
  String uid = message.substring(colon + 2);
  
  // Create Firestore document
  FirebaseJson json;
  json.set("fields/timestamp/stringValue", timestamp);
  json.set("fields/event/stringValue", event);
  json.set("fields/uid/stringValue", uid);
  json.set("fields/sent/booleanValue", sent == "true");
  
  String documentPath = "projects/" + String(FIREBASE_PROJECT_ID) + "/databases/(default)/documents/access_logs";
  
  if (Firebase.Firestore.createDocument(&fbdo, FIREBASE_PROJECT_ID, "", json.raw(), "access_logs")) {
    Serial.println("[FirebaseManager] Log sent to Firestore");
    return true;
  } else {
    Serial.println("[FirebaseManager] Failed to send log: " + fbdo.errorReason());
    return false;
  }
}