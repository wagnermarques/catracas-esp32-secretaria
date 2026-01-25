#include <Arduino.h>
#include <SPIFFS.h>
#include <vector>
#include "tasks/FirebaseTask.h"
#include "tasks/FirebaseManager.h"

extern FirebaseManager firebaseManager;

void FirebaseTask(void *parameter) {
  Serial.println("[FirebaseTask] Started on Core " + String(xPortGetCoreID()));
  
  while(true) {
    // Read logs.txt
    File file = SPIFFS.open("/logs.txt", "r");
    if (file) {
      std::vector<String> remainingLines;
      bool hasChanges = false;
      
      while (file.available()) {
        String line = file.readStringUntil('\n');
        line.trim();
        if (line.length() > 0) {
          // Check if ends with "false"
          if (line.endsWith(" false")) {
            // Try to send
            if (firebaseManager.sendLogToFirestore(line)) {
              // Success, don't keep
              hasChanges = true;
              Serial.println("[FirebaseTask] Sent and removed: " + line);
            } else {
              // Failed, keep
              remainingLines.push_back(line);
            }
          } else {
            // Already sent or invalid, keep
            remainingLines.push_back(line);
          }
        }
      }
      file.close();
      
      // If changes, rewrite file
      if (hasChanges) {
        File newFile = SPIFFS.open("/logs.txt", "w");
        if (newFile) {
          for (const String& l : remainingLines) {
            newFile.println(l);
          }
          newFile.close();
          Serial.println("[FirebaseTask] Logs updated, removed sent entries");
        } else {
          Serial.println("[FirebaseTask] Failed to rewrite logs.txt");
        }
      }
    } else {
      Serial.println("[FirebaseTask] Failed to open /logs.txt");
    }
    
    // Wait before next check
    vTaskDelay(30000 / portTICK_PERIOD_MS);  // 30 seconds
  }
}

void createFirebaseTask() {
  xTaskCreatePinnedToCore(
    FirebaseTask,     // Task function
    "FirebaseTask",   // Task name
    10000,            // Stack size (bytes)
    NULL,             // Parameters
    0,                // Priority (low)
    NULL,             // Task handle (not needed)
    1                 // Core 1
  );
}