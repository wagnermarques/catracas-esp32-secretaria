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
  
  while(true) {
    char msg[MAX_MSG_LEN];
    if (xQueueReceive(displayQueue, &msg, portMAX_DELAY) == pdPASS) {
      Serial.println("[DisplayTask] Displaying: " + String(msg));
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(msg);
    }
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