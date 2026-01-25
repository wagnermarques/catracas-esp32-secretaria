#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "tasks/DisplayTask.h"

// Assuming LCD is declared globally in main.cpp
extern LiquidCrystal_I2C lcd;
extern QueueHandle_t displayQueue;

const int MAX_MSG_LEN = 32;

// Task function
void DisplayTask(void *parameter) {
  Serial.println("[DisplayTask] Started on Core " + String(xPortGetCoreID()));
  
  static bool displayingMessage = false;
  static unsigned long displayStartTime = 0;
  const unsigned long DISPLAY_DURATION = 3000;  // 3 seconds
  
  while(true) {
    char msg[MAX_MSG_LEN];
    
    // Check for new messages (non-blocking)
    if (xQueueReceive(displayQueue, &msg, 0) == pdPASS) {
      Serial.println("[DisplayTask] Displaying: " + String(msg));
      lcd.clear();
      
      if (strcmp(msg, "Passe a carteirinha!") == 0) {
        // Split message across two lines
        lcd.setCursor(0, 0);
        lcd.print("Passe a");
        lcd.setCursor(0, 1);
        lcd.print("Carteirinha!");
      } else if (strcmp(msg, "Acesso Liberado!") == 0) {
        // Split message across two lines
        lcd.setCursor(0, 0);
        lcd.print("Acesso");
        lcd.setCursor(0, 1);
        lcd.print("Liberado!");
      } else if (strcmp(msg, "Acesso Negado!") == 0) {
        // Split message across two lines
        lcd.setCursor(0, 0);
        lcd.print("Acesso");
        lcd.setCursor(0, 1);
        lcd.print("Negado!");
      } else {
        // Single line display
        lcd.setCursor(0, 0);
        lcd.print(msg);
      }
      
      displayingMessage = true;
      displayStartTime = millis();
    }
    
    // Check if display duration has expired
    if (displayingMessage && (millis() - displayStartTime >= DISPLAY_DURATION)) {
      Serial.println("[DisplayTask] Clearing display after timeout");
      lcd.clear();
      displayingMessage = false;
    }
    
    // Small delay to prevent overwhelming the loop
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

// Function to create the task
void createDisplayTask() {
  xTaskCreatePinnedToCore(
    DisplayTask,        // Task function
    "DisplayTask",      // Task name
    10000,              // Stack size (bytes)
    NULL,               // Parameters
    1,                  // Priority
    NULL,               // Task handle (not needed)
    0                   // Core 0
  );
}

// Function to send message to display
void displayMessage(const char* msg) {
  char buffer[MAX_MSG_LEN];
  strncpy(buffer, msg, MAX_MSG_LEN - 1);
  buffer[MAX_MSG_LEN - 1] = '\0';
  xQueueSend(displayQueue, &buffer, portMAX_DELAY);
}