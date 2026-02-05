#ifndef CONFIG_H
#define CONFIG_H

// --- WiFi Configuration ---
extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;

// --- System Settings ---
const char* const STATION_ID = "secretaria_cadastro";
const char* const WEB_SERVICE_URL = "http://192.168.3.102/carteirinha-api";

const char* const WEB_SERVICE_LOCAL = "secretaria_vostro";
const int MAX_MSG_LEN = 32;

// --- Pin Definitions (Baseado no esquema do Print) ---
// Note que aqui o RST mudou para o pino 22
#define SS_PIN        5   // SDA no RFID conectado ao D5
#define RST_PIN       22  // RST no RFID conectado ao D22 (Fio Branco)
#define SCK_PIN       18  // SCK no RFID conectado ao D18
#define MISO_PIN      19  // MISO no RFID conectado ao D19
#define MOSI_PIN      23  // MOSI no RFID conectado ao D23

// --- LEDs de Feedback (Visualizados no Protoboard) ---
#define LED_VERDE     2   // LED de sucesso na leitura (Pino D2)
#define LED_VERMELHO  4   // LED de erro ou cartão inválido (Pino D4)

#endif
