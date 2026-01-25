#include <Arduino.h>
#include "tasks/InfoTask.h"

// Task function
void InfoTask(void *parameter) {
  Serial.println("[InfoTask] Started on Core " + String(xPortGetCoreID()));
  
  while(true) {
    Serial.println("\n[InfoTask] System Info:");
    Serial.print("  Free Heap: ");
    Serial.print(ESP.getFreeHeap());
    Serial.println(" bytes");
    
    Serial.print("  Tasks Running: ");
    Serial.println(uxTaskGetNumberOfTasks());
    
    Serial.print("  Uptime: ");
    Serial.print(millis() / 1000);
    Serial.println(" seconds");
    
    Serial.print("  CPU Frequency: ");
    Serial.print(getCpuFrequencyMhz());
    Serial.println(" MHz");
    
    vTaskDelay(5000 / portTICK_PERIOD_MS);
  }
}

// Function to create the task
void createInfoTask() {
  xTaskCreatePinnedToCore(
    InfoTask,           // Task function
    "InfoTask",         // Task name
    10000,              // Stack size (bytes)
    NULL,               // Parameters
    1,                  // Priority
    NULL,               // Task handle (not needed)
    1                   // Core 1
  );
}