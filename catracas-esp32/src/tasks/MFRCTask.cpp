#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>
#include "Config.h"
#include "tasks/MFRCTask.h"


// Assuming MFRC522 is declared globally in main.cpp
extern MFRC522 mfrc522;

// Task function
void MFRCTask(void *parameter) {
  Serial.println("[MFRCTask] Started on Core " + String(xPortGetCoreID()));
  

  static unsigned long lastPromptTime = 0;
  
  while(true) {
    //Serial.println("[MFRCTask] Check if a new card is present");
    if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
      Serial.println("[MFRCTask] Card detected and read successfully");
      
      Serial.print("[MFRCTask] Card UID: ");
      for (byte i = 0; i < mfrc522.uid.size; i++) {
        Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
        Serial.print(mfrc522.uid.uidByte[i], HEX);
      }
      Serial.println();
      
      // Reset prompt timer so it doesn't appear immediately after access
      lastPromptTime = millis();

      // Halt PICC and stop encryption
      mfrc522.PICC_HaltA();
      mfrc522.PCD_StopCrypto1();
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