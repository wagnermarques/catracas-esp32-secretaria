#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>
#include "tasks/MFRCTask.h"
#include "tasks/DisplayTask.h"
#include "tasks/LedTask.h"

// Assuming MFRC522 is declared globally in main.cpp
extern MFRC522 mfrc522;
extern byte allowedUIDs[][4];

// Task function
void MFRCTask(void *parameter) {
  Serial.println("[MFRCTask] Started on Core " + String(xPortGetCoreID()));
  
  sendLedCommand(READING);
  
  static unsigned long lastPromptTime = 0;
  
  while(true) {
    Serial.println("[MFRCTask] Check if a new card is present");
    if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
      Serial.println("[MFRCTask] Card detected and read successfully");
      
      Serial.print("[MFRCTask] Card UID: ");
      for (byte i = 0; i < mfrc522.uid.size; i++) {
        Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
        Serial.print(mfrc522.uid.uidByte[i], HEX);
      }
      Serial.println();

      Serial.println("[MFRCTask] Check if UID is authorized");
      bool authorized = false;
      for (int i = 0; i < NUM_UIDS; i++) {
        if (memcmp(mfrc522.uid.uidByte, allowedUIDs[i], 4) == 0) {
          authorized = true;
          break;
        }
      }

      if (authorized) {
        displayMessage("Acesso Liberado!");
        sendLedCommand(GRANTED);
        Serial.println("[MFRCTask] Access Granted");
        // Add your access granted logic here (e.g., open gate)
      } else {
        displayMessage("Acesso Negado!");
        sendLedCommand(DENIED);
        Serial.println("[MFRCTask] Access Denied");
        // Add your access denied logic here
      }

      // Halt PICC and stop encryption
      mfrc522.PICC_HaltA();
      mfrc522.PCD_StopCrypto1();
    }

    // Send prompt message every 5 seconds if no card activity
    if (millis() - lastPromptTime >= 5000) {
      displayMessage("Passe a carteirinha!");
      lastPromptTime = millis();
    }

    // Small delay to prevent overwhelming the loop
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

// Function to create the task
void createMFRCTask() {
  xTaskCreatePinnedToCore(
    MFRCTask,        // Task function
    "MFRCTask",      // Task name
    10000,           // Stack size (bytes)
    NULL,            // Parameters
    1,               // Priority
    NULL,            // Task handle (not needed)
    0                // Core 0
  );
}