#include <Arduino.h>
#include <vector>
#include <string>
#include "tasks/UidCheckTask.h"

std::vector<std::string> allowedUIDs;
QueueHandle_t uidQueue;
QueueHandle_t resultQueue;

void UidCheckTask(void *parameter) {
  Serial.println("[UidCheckTask] Started on Core " + String(xPortGetCoreID()));
  
  while(true) {
    UidRequest req;
    if (xQueueReceive(uidQueue, &req, portMAX_DELAY) == pdPASS) {
      std::string uidStr = req.uid;
      bool found = false;
      for (auto& allowed : allowedUIDs) {
        if (allowed == uidStr) {
          found = true;
          break;
        }
      }
      xQueueSend(resultQueue, &found, portMAX_DELAY);
    }
  }
}

void createUidCheckTask() {
  uidQueue = xQueueCreate(5, sizeof(UidRequest));
  resultQueue = xQueueCreate(5, sizeof(bool));
  xTaskCreatePinnedToCore(
    UidCheckTask,   // Task function
    "UidCheckTask", // Task name
    10000,          // Stack size (bytes)
    NULL,           // Parameters
    1,              // Priority
    NULL,           // Task handle (not needed)
    0               // Core 0
  );
}