#include <Arduino.h>
#include <WiFiManager.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>


#include "tasks/BlinkTask.h"
#include "tasks/InfoTask.h"
#include "tasks/DisplayTask.h"
#include "tasks/MFRCTask.h"
#include "tasks/LedTask.h"


// WiFi
const char* WIFI_SSID = "wjr2g";
const char* WIFI_PASSWORD = "180910ra";
WiFiManager wifiManager(WIFI_SSID, WIFI_PASSWORD);

// Display
const int MAX_MSG_LEN = 32;
QueueHandle_t displayQueue;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Configuração dos Pinos ---
#define SDA_PIN      21
#define SCL_PIN      22
#define SCK_PIN      18 // Serial Clock
#define MISO_PIN     19 // MISO = Master In Slave Out
#define MOSI_PIN     23 // MOSI = Master Out Slave In
#define SS_PIN       5  // SS/SDA = Slave Select
#define RST_PIN      27
#define BUZZER_PIN   26
#define TRINCA_PIN   32 // NOVO PINO PARA O OPTO/TIP122
#define LED_VERDE    4
#define LED_VERMELHO 15
#define LED_AMARELO  13

// Leitor RFID
MFRC522 mfrc522(SS_PIN, RST_PIN);


// ##### Configurações do Sistema #####
const unsigned long TEMPO_CATRACA_ABERTA = 3000; 

// Lista local de Cartoes RFID UIDs autorizados
byte allowedUIDs[][4] = {
    {0x96, 0x9F, 0xD2, 0x5F},
    {0xA9, 0x2E, 0x69, 0x35}
};
const int NUM_UIDS = sizeof(allowedUIDs) / sizeof(allowedUIDs[0]);

// Variáveis de Controle
bool catracaAberta = false;
unsigned long tempoAbertura = 0;
bool emEstadoDeAcesso = false; 
unsigned long tempoAnteriorLedAmarelo = 0;
const long intervaloPisca = 400;
bool estadoLedAmarelo = LOW;


void setup() {
  Serial.begin(115200);
  delay(1000);

  // Initialize I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize SPI
  SPI.begin();


  // Initialize MFRC522
  mfrc522.PCD_Init();

  // Create display queue
  displayQueue = xQueueCreate(5, MAX_MSG_LEN * sizeof(char));

  // Create LED queue and task
  createLedTask();

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Test message
  displayMessage("Iniciando...");
  displayMessage("Conectando WiFi...");

  // Connect to WiFi
  if (wifiManager.connect()) {
    displayMessage("WiFi Conectado!");
    Serial.println("WiFi Conectado!");
  } else {
    displayMessage("WiFi Connect falhou!");
    Serial.println("WiFi Connect falhou!");
  }

  Serial.println("\n╔════════════════════════════════╗");
  Serial.println("║   ESP32 FreeRTOS Application   ║");
  Serial.println("╚════════════════════════════════╝");
  
  // Create tasks
  //createBlinkTask();
  //createInfoTask();
  createDisplayTask();
  createMFRCTask();
  
  Serial.println("Setup complete!");
}

void loop() {
  // Main loop runs as a task on Core 1
  // Keep it lightweight or empty when using FreeRTOS tasks
  vTaskDelay(10000 / portTICK_PERIOD_MS);
}
