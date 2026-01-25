#include <Arduino.h>
#include "tasks/BlinkTask.h"

// Task function
void BlinkTask(void *parameter) {
  pinMode(2, OUTPUT);
  
  Serial.println("[BlinkTask] Started on Core " + String(xPortGetCoreID()));
  
  while(true) {
    digitalWrite(2, HIGH);
    Serial.println("[BlinkTask] LED ON");
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    
    digitalWrite(2, LOW);
    Serial.println("[BlinkTask] LED OFF");
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

// Function to create the task
void createBlinkTask() {
  xTaskCreatePinnedToCore(
    BlinkTask,          // Task function
    "BlinkTask",        // Task name
    10000,              // Stack size (bytes)
    NULL,               // Parameters
    1,                  // Priority
    NULL,               // Task handle (not needed)
    0                   // Core 0
  );
}