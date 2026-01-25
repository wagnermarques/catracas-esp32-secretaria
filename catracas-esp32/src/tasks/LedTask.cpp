#include <Arduino.h>
#include "tasks/LedTask.h"

QueueHandle_t ledQueue;

const int LED_VERDE = 4;
const int LED_VERMELHO = 15;
const int LED_AMARELO = 13;

void LedTask(void *parameter) {
  Serial.println("[LedTask] Started on Core " + String(xPortGetCoreID()));
  
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  
  // Start with reading state
  digitalWrite(LED_AMARELO, HIGH);
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_VERMELHO, LOW);
  
  while(true) {
    LedCommand cmd;
    if (xQueueReceive(ledQueue, &cmd, portMAX_DELAY) == pdPASS) {
      switch(cmd) {
        case READING:
          digitalWrite(LED_AMARELO, HIGH);
          digitalWrite(LED_VERDE, LOW);
          digitalWrite(LED_VERMELHO, LOW);
          break;
        case GRANTED:
          digitalWrite(LED_VERDE, HIGH);
          digitalWrite(LED_AMARELO, LOW);
          digitalWrite(LED_VERMELHO, LOW);
          vTaskDelay(3000 / portTICK_PERIOD_MS);
          digitalWrite(LED_AMARELO, HIGH);
          digitalWrite(LED_VERDE, LOW);
          digitalWrite(LED_VERMELHO, LOW);
          break;
        case DENIED:
          digitalWrite(LED_VERMELHO, HIGH);
          digitalWrite(LED_AMARELO, LOW);
          digitalWrite(LED_VERDE, LOW);
          vTaskDelay(3000 / portTICK_PERIOD_MS);
          digitalWrite(LED_AMARELO, HIGH);
          digitalWrite(LED_VERMELHO, LOW);
          digitalWrite(LED_VERDE, LOW);
          break;
      }
    }
  }
}

void createLedTask() {
  ledQueue = xQueueCreate(5, sizeof(LedCommand));
  xTaskCreatePinnedToCore(
    LedTask,        // Task function
    "LedTask",      // Task name
    10000,          // Stack size (bytes)
    NULL,           // Parameters
    1,              // Priority
    NULL,           // Task handle (not needed)
    0               // Core 0
  );
}

void sendLedCommand(LedCommand cmd) {
  xQueueSend(ledQueue, &cmd, portMAX_DELAY);
}