#ifndef CONFIG_H
#define CONFIG_H

// --- WiFi Configuration ---
extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;

// --- System Settings ---
const char* const CATRACA_ID = "catraca1";
const unsigned long TEMPO_CATRACA_ABERTA = 3000; 
const int MAX_MSG_LEN = 32;

// --- Pin Definitions ---
#define SDA_PIN      21
#define SCL_PIN      22
#define SCK_PIN      18
#define MISO_PIN     19
#define MOSI_PIN     23
#define SS_PIN       5
#define RST_PIN      27
#define BUZZER_PIN   26
#define TRINCA_PIN   32 // NOVO PINO PARA O OPTO/TIP122
#define LED_VERDE    4
#define LED_VERMELHO 15
#define LED_AMARELO  13

#endif
