#include <Arduino.h>
#include <WiFiManager.h>
#include <WebServer.h>
#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <SPIFFS.h>
#include <vector>
#include <string>
#include <WiFiUdp.h>
#include <NTPClient.h>

#include "Config.h"
#include "WebServiceClient.h"
#include "tasks/MFRCTask.h"

// --- WiFi Configuration ---
const char* WIFI_SSID = "wjr2g";
const char* WIFI_PASSWORD = "180910ra";

//INstanciaas
WiFiManager wifi(WIFI_SSID, WIFI_PASSWORD);
MFRC522 mfrc522(SS_PIN, RST_PIN);
WebServiceClient webService(WEB_SERVICE_URL);
WebServer server(80);

// Variaveis Globais
// Controle de Duplicidade na leitura do rfid
String lastUid = "";
String lastUidRead = "";
unsigned long lastSendTime = 0;
const unsigned long DEBOUNCE_TIME = 5000;
String feedbackStatus = "Aguardando leitura...";

// --- Página HTML (Armazenada na memória Flash) ---
void handleRoot() {
  String html = "<html><head><meta charset='UTF-8'><title>Secretaria Etec</title>";
  html += "<style>body{font-family:sans-serif;text-align:center;padding:50px;background:#f4f4f4;}";
  html += ".box{background:white;padding:30px;border-radius:10px;display:inline-block;box-shadow:0 2px 10px rgba(0,0,0,0.1);}";
  html += "input{padding:10px;margin:10px;width:80%;} button{background:#27ae60;color:white;padding:10px 20px;border:none;cursor:pointer;}</style>";
  html += "<script>setInterval(() => { if(!document.getElementById('nome').matches(':focus')) location.reload(); }, 3000);</script>"; // Auto-refresh se não estiver digitando
  html += "</head><body><div class='box'>";
  html += "<h2>Cadastro de Aluno (RFID)</h2>";
  html += "<p><strong>UID Lido:</strong> <span style='color:red;font-size:1.5em;'>" + lastUidRead + "</span></p>";
  html += "<form action='/cadastrar' method='POST'>";
  html += "<input type='hidden' name='uid' value='" + lastUidRead + "'>";
  html += "<input type='text' name='nome' id='nome' placeholder='Nome do Aluno' required><br>";
  html += "<button type='submit'>Vincular e Enviar ao Webservice</button>";
  html += "</form><p>" + feedbackStatus + "</p></div></body></html>";
  
  server.send(200, "text/html", html);
}

void handleCadastrar() {
  String uid = server.hasArg("uid") ? server.arg("uid") : "";
  String nome = server.hasArg("nome") ? server.arg("nome") : "";

  if (uid.length() == 0 || nome.length() == 0) {
    feedbackStatus = "Erro: UID ou nome ausente.";
  } else {
    int httpResponseCode = 0;
    bool ok = webService.sendCadastro(uid, nome, WEB_SERVICE_LOCAL, httpResponseCode);

    if (ok) {
      feedbackStatus = "Cadastro enviado. HTTP " + String(httpResponseCode) + ".";
      digitalWrite(LED_VERDE, HIGH);
      delay(150);
      digitalWrite(LED_VERDE, LOW);
    } else {
      String resp = webService.getLastResponse();
      if (resp.length() > 0) {
        feedbackStatus = "Falha ao enviar: " + resp;
      } else {
        feedbackStatus = "Falha ao enviar: " + webService.getLastError();
      }
      digitalWrite(LED_VERMELHO, HIGH);
      delay(150);
      digitalWrite(LED_VERMELHO, LOW);
    }
  }

  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n╔════════════════════════════════╗");
  Serial.println("║   ESP32 (Secretaria) FreeRTOS Application   ║");
  Serial.println("╚════════════════════════════════╝");
  
  //Conecta no wifi
  if (wifi.connect()) {
    server.on("/", handleRoot);
    server.on("/cadastrar", HTTP_POST, handleCadastrar);
    server.begin();
    Serial.println("Rede da secretaria pronta.");
    Serial.println("internal web server: / handleRoot");
    Serial.println("internal web server: server.on(\"/cadastrar\", HTTP_POST, handleCadastrar);");
  }

  while (!Serial); // Aguarda a abertura do monitor serial

  SPI.begin();        // Inicia o barramento SPI
  mfrc522.PCD_Init(); // Inicia o módulo MFRC522

  Serial.println("--- Sistema de Cadastro (Secretaria) ---");
  Serial.println("Aproxime a nova carteirinha para ler o UID...");
  Serial.println("void setup() {... complete!");
}



void loop() {

  server.handleClient(); //Processa requisições web

  // nao vai fazer sentido funcionar sem internet
  if (!wifi.isConnected()) {
    wifi.connect();
    return;
  }

  // Loga o IP local periodicamente (evita spam no serial)
  static unsigned long lastIpLog = 0;
  const unsigned long IP_LOG_INTERVAL_MS = 5000;
  if (millis() - lastIpLog >= IP_LOG_INTERVAL_MS) {
    lastIpLog = millis();
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
  }

  // Verifica se há um novo cartão presente
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }



  // Loop para converter os bytes do UID em Hexadecimal
  String currentUid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    currentUid += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    currentUid += String(mfrc522.uid.uidByte[i], HEX);
  }
  currentUid.toUpperCase();
  lastUidRead = currentUid;
  feedbackStatus = "Cartão detectado! Digite o nome e clique em enviar.";


  // Lógica Anti-Duplicidade (para não cadastrar o mesmo aluno 3x seguidas)
  if (currentUid == lastUid && (millis() - lastSendTime < DEBOUNCE_TIME)) {
    mfrc522.PICC_HaltA();
    return; 
  }

  Serial.print("ID da Carteirinha: ");
  Serial.println(currentUid);



  // Envio para o Webservice
  Serial.println("Envio para o Webservice: " + currentUid);
  int httpResponseCode = 0;
  bool ok = webService.sendUid(currentUid, WEB_SERVICE_LOCAL, httpResponseCode);

  if (ok) {
    Serial.print("Servidor respondeu: ");
    Serial.println(httpResponseCode);
    digitalWrite(LED_VERDE, HIGH);
    delay(300);
    digitalWrite(LED_VERDE, LOW);
  } else {
    Serial.print("Erro de conexão com Webservice: ");
    Serial.println(webService.getLastError());
  }



  // Instrução para o próximo cadastro
  Serial.println("Aguardando próxima leitura...\n");

  // Atualiza controles
  lastUid = currentUid;
  lastSendTime = millis();

  // Interrompe a comunicação com o cartão atual
  mfrc522.PICC_HaltA();
}
