#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>
#include "Config.h"
#include "tasks/MFRCTask.h"
#include "tasks/DisplayTask.h"
#include "tasks/LedTask.h"
#include "tasks/UidCheckTask.h"
#include "tasks/LogTask.h"

// Assuming MFRC522 is declared globally in main.cpp
extern MFRC522 mfrc522;

// Task function
void MFRCTask(void *parameter) {
  Serial.println("[MFRCTask] Started on Core " + String(xPortGetCoreID()));
  
  sendLedCommand(READING);
  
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

      Serial.println("[MFRCTask] Check if UID is authorized");
      // Send UID to check task
      char uidStr[20];
      sprintf(uidStr, "%02X:%02X:%02X:%02X", 
              mfrc522.uid.uidByte[0], mfrc522.uid.uidByte[1], 
              mfrc522.uid.uidByte[2], mfrc522.uid.uidByte[3]);
      UidRequest req;
      strcpy(req.uid, uidStr);
      xQueueSend(uidQueue, &req, portMAX_DELAY);
      
      bool authorized;
      xQueueReceive(resultQueue, &authorized, portMAX_DELAY);

      if (authorized) {
        displayMessage("Acesso Liberado!");
        sendLedCommand(GRANTED); // This now triggers LEDs and solenoid
        char logMsg[50];
        sprintf(logMsg, "Access Granted: %s", uidStr);
        sendLogMessage(logMsg);
        Serial.println("[MFRCTask] Access Granted");
        
        // Wait for the feedback duration (lock open time) to prevent re-reads
        vTaskDelay(TEMPO_CATRACA_ABERTA / portTICK_PERIOD_MS);
        
      } else {
        displayMessage("Acesso Negado!");
        sendLedCommand(DENIED); // This now triggers Red LED and error bleeps
        char logMsg[50];
        sprintf(logMsg, "Access Denied: %s", uidStr);
        sendLogMessage(logMsg);
        Serial.println("[MFRCTask] Access Denied");
        
        // Wait for error feedback duration (approx 3s)
        vTaskDelay(3000 / portTICK_PERIOD_MS);
      }
      
      // Reset prompt timer so it doesn't appear immediately after access
      lastPromptTime = millis();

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