#include <Arduino.h>
#include <SPIFFS.h>
#include <NTPClient.h>
#include "tasks/LogTask.h"

extern NTPClient timeClient;

QueueHandle_t logQueue;

void LogTask(void *parameter) {
  Serial.println("[LogTask] Started on Core " + String(xPortGetCoreID()));
  
  while(true) {
    LogMessage logMsg;
    if (xQueueReceive(logQueue, &logMsg, portMAX_DELAY) == pdPASS) {
      // Open log file for append
      File file = SPIFFS.open("/logs.txt", "a");
      if (file) {
        // Add timestamp
        String timestamp = timeClient.getFormattedTime();
        file.printf("[%s] %s false\n", timestamp.c_str(), logMsg.msg);
        file.close();
        Serial.println("[LogTask] Logged: " + String(logMsg.msg));
      } else {
        Serial.println("[LogTask] Failed to open /logs.txt for logging");
      }
    }
  }
}

void createLogTask() {
  logQueue = xQueueCreate(10, sizeof(LogMessage));
  xTaskCreatePinnedToCore(
    LogTask,      // Task function
    "LogTask",    // Task name
    10000,        // Stack size (bytes)
    NULL,         // Parameters
    1,            // Priority
    NULL,         // Task handle (not needed)
    1             // Core 1 (since user plans more tasks on Core 1)
  );
}

void sendLogMessage(const char* message) {
  LogMessage logMsg;
  strncpy(logMsg.msg, message, MAX_LOG_MSG_LEN - 1);
  logMsg.msg[MAX_LOG_MSG_LEN - 1] = '\0';
  xQueueSend(logQueue, &logMsg, portMAX_DELAY);
}