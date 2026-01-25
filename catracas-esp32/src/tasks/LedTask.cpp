#include <Arduino.h>
#include "tasks/LedTask.h"
#include "Config.h"

QueueHandle_t ledQueue;

void LedTask(void *parameter) {
  Serial.println("[LedTask] Started on Core " + String(xPortGetCoreID()));
  
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TRINCA_PIN, OUTPUT);
  
  // Start with reading state and locked
  digitalWrite(LED_AMARELO, HIGH);
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_VERMELHO, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  
  // FAIL-SAFE logic: HIGH = Locked (Energized), LOW = Open (De-energized)
  digitalWrite(TRINCA_PIN, HIGH); 
  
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
          Serial.println("[LedTask] Access GRANTED - Unlocking solenoid");
          digitalWrite(LED_VERDE, HIGH);
          digitalWrite(LED_AMARELO, LOW);
          digitalWrite(LED_VERMELHO, LOW);
          
          // Unlock solenoid
          digitalWrite(TRINCA_PIN, LOW);
          
          // Success beep
          digitalWrite(BUZZER_PIN, HIGH);
          vTaskDelay(200 / portTICK_PERIOD_MS);
          digitalWrite(BUZZER_PIN, LOW);
          
          // Wait for turnstile time
          vTaskDelay((TEMPO_CATRACA_ABERTA - 200) / portTICK_PERIOD_MS);
          
          // Relock solenoid
          digitalWrite(TRINCA_PIN, HIGH);
          Serial.println("[LedTask] Locking solenoid");
          
          digitalWrite(LED_AMARELO, HIGH);
          digitalWrite(LED_VERDE, LOW);
          digitalWrite(LED_VERMELHO, LOW);
          break;
        case DENIED:
          Serial.println("[LedTask] Access DENIED");
          digitalWrite(LED_VERMELHO, HIGH);
          digitalWrite(LED_AMARELO, LOW);
          digitalWrite(LED_VERDE, LOW);
          
          // Error beeps
          for(int i=0; i<3; i++) {
            digitalWrite(BUZZER_PIN, HIGH);
            vTaskDelay(100 / portTICK_PERIOD_MS);
            digitalWrite(BUZZER_PIN, LOW);
            vTaskDelay(100 / portTICK_PERIOD_MS);
          }
          
          vTaskDelay(2400 / portTICK_PERIOD_MS); // Remainder of 3s feedback
          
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