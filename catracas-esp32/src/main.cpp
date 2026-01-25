#include <Arduino.h>
#include <WiFiManager.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <SPIFFS.h>
#include <vector>
#include <string>
#include <WiFiUdp.h>
#include <NTPClient.h>


#include "tasks/BlinkTask.h"
#include "tasks/InfoTask.h"
#include "tasks/DisplayTask.h"
#include "tasks/MFRCTask.h"
#include "tasks/LedTask.h"
#include "tasks/UidCheckTask.h"
#include "tasks/LogTask.h"
#include "tasks/FirebaseManager.h"
#include "tasks/FirebaseTask.h"


// WiFi
const char* WIFI_SSID = "wjr2g";
const char* WIFI_PASSWORD = "180910ra";
WiFiManager wifiManager(WIFI_SSID, WIFI_PASSWORD);

// NTP
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "a.ntp.br", -10800, 60000); // Brazil timezone UTC-3, update every 60s

// Firebase
FirebaseManager firebaseManager;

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

// UIDs autorizados carregados do arquivo
// allowedUIDs será populado do SPIFFS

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

  // Initialize SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS Mount Failed");
  } else {
    Serial.println("SPIFFS Mounted");
    // Load allowed UIDs from file
    File file = SPIFFS.open("/uids.txt", "r");
    if (file) {
      allowedUIDs.clear();
      while (file.available()) {
        String line = file.readStringUntil('\n');
        line.trim();
        if (line.length() > 0) {
          allowedUIDs.push_back(line.c_str());
        }
      }
      file.close();
      Serial.println("Loaded " + String(allowedUIDs.size()) + " UIDs from /uids.txt");
      // If no UIDs loaded, add default
      if (allowedUIDs.empty()) {
        allowedUIDs.push_back("96:9F:D2:5F");
        Serial.println("Added default UID: 96:9F:D2:5F");
      }
      // Print loaded UIDs for verification
      Serial.println("Allowed UIDs:");
      for (const auto& uid : allowedUIDs) {
        Serial.println(uid.c_str());
      }
    } else {
      Serial.println("Failed to open /uids.txt, creating sample file");
      // Create sample file
      File newFile = SPIFFS.open("/uids.txt", "w");
      if (newFile) {
        newFile.println("96:9F:D2:5F");
        newFile.println("A9:2E:69:35");
        newFile.close();
        Serial.println("Created /uids.txt with sample UIDs");
        // Reload
        file = SPIFFS.open("/uids.txt", "r");
        if (file) {
          allowedUIDs.clear();
          while (file.available()) {
            String line = file.readStringUntil('\n');
            line.trim();
            if (line.length() > 0) {
              allowedUIDs.push_back(line.c_str());
            }
          }
          file.close();
          Serial.println("Loaded " + String(allowedUIDs.size()) + " UIDs from /uids.txt");
          // Print loaded UIDs for verification
          Serial.println("Allowed UIDs:");
          for (const auto& uid : allowedUIDs) {
            Serial.println(uid.c_str());
          }
        }
      } else {
        Serial.println("Failed to create /uids.txt");
      }
    }
  }

  // Initialize MFRC522
  mfrc522.PCD_Init();

  // Create display queue
  displayQueue = xQueueCreate(5, MAX_MSG_LEN * sizeof(char));

  // Create LED queue and task
  createLedTask();

  // Create UID check task
  createUidCheckTask();

  // Create log task
  createLogTask();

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
    
    // Sync NTP
    timeClient.begin();
    if (timeClient.update()) {
      Serial.println("NTP Sync successful: " + timeClient.getFormattedTime());
      displayMessage("NTP Sincronizado!");
      
      // Init Firebase
      firebaseManager.init();
      displayMessage("Firebase OK!");
      
      // Create Firebase task
      createFirebaseTask();
    } else {
      Serial.println("NTP Sync failed!");
      displayMessage("NTP Falhou!");
      // Don't proceed without time
      while(true) {
        vTaskDelay(1000 / portTICK_PERIOD_MS);
      }
    }
  } else {
    displayMessage("WiFi Connect falhou!");
    Serial.println("WiFi Connect falhou!");
    // Don't proceed without WiFi
    while(true) {
      vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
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
  
  // Print existing logs for verification
  File logFile = SPIFFS.open("/logs.txt", "r");
  if (logFile) {
    Serial.println("Existing Logs:");
    while (logFile.available()) {
      Serial.write(logFile.read());
    }
    logFile.close();
  } else {
    Serial.println("No existing logs found.");
  }
}

void loop() {
  // Main loop runs as a task on Core 1
  // Keep it lightweight or empty when using FreeRTOS tasks
  vTaskDelay(10000 / portTICK_PERIOD_MS);
}
