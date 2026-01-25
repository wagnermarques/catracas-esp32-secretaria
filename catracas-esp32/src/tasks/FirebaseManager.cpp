#include <Arduino.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include "tasks/FirebaseManager.h"
#include <addons/TokenHelper.h> // Provide the token generation process info.

#define FIREBASE_PROJECT_ID "catracase211"

FirebaseManager::FirebaseManager() {
  // Constructor
}

void FirebaseManager::init() {
  // Load and parse Firebase key from SPIFFS
  File file = SPIFFS.open("/firebase-key.json", "r");
  if (file) {    
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, file);
    file.close();

    if (error) {
      Serial.println("[FirebaseManager] JSON parse failed: " + String(error.c_str()));
      return;
    }
    
    // Set config
    // We must persist these strings in class members because FirebaseConfig 
    // only stores pointers (const char*) to them.
    this->client_email = doc["client_email"].as<String>();
    this->project_id = doc["project_id"].as<String>();
    this->private_key = doc["private_key"].as<String>();

    config.service_account.data.client_email = this->client_email.c_str();
    config.service_account.data.project_id = this->project_id.c_str();
    config.service_account.data.private_key = this->private_key.c_str();
    config.api_key = ""; // Not needed for service account
    
    // Assign the callback function for the long running token generation task
    config.token_status_callback = tokenStatusCallback; 
    
    Firebase.begin(&config, &auth);
    Firebase.reconnectWiFi(true);
    
    Serial.println("[FirebaseManager] Initialized with parsed credentials");
  } else {
    Serial.println("[FirebaseManager] Failed to load Firebase key from /firebase-key.json");
  }
}

bool FirebaseManager::sendLogToFirestore(const String& logLine) {
  if (!Firebase.ready()) {
    Serial.println("[FirebaseManager] Firebase not ready yet (waiting for token)...");
    return false;
  }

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
  
  // Create document in "access_logs" collection
  // The library handles the project ID and database ID from config if not provided, 
  // but it's safer to be explicit if needed.
  if (Firebase.Firestore.createDocument(&fbdo, FIREBASE_PROJECT_ID, "", "access_logs", json.raw())) {
    Serial.println("[FirebaseManager] Log sent to Firestore");
    return true;
  } else {
    Serial.println("[FirebaseManager] Failed to send log: " + fbdo.errorReason());
    return false;
  }
}
