#include <WiFi.h>
#include <HTTPClient.h>

#include "WebServiceClient.h"

WebServiceClient::WebServiceClient(const char* url, uint16_t timeoutMs) {
  this->url = url;
  this->timeoutMs = timeoutMs;
  Serial.println("[WebServiceClient] ctor");
  Serial.print("[WebServiceClient] url: ");
  Serial.println(this->url);
  Serial.print("[WebServiceClient] timeoutMs: ");
  Serial.println(this->timeoutMs);
}

bool WebServiceClient::sendUid(const String& uid, const String& local, int& httpCode) {
  Serial.println("[WebServiceClient] sendUid()");
  Serial.print("[WebServiceClient] uid: ");
  Serial.println(uid);
  Serial.print("[WebServiceClient] local: ");
  Serial.println(local);
  Serial.print("[WebServiceClient] url: ");
  Serial.println(url);
  Serial.print("[WebServiceClient] timeoutMs: ");
  Serial.println(timeoutMs);

  lastError = "";
  lastResponse = "";
  httpCode = -1;

  if (WiFi.status() != WL_CONNECTED) {
    lastError = "WiFi not connected";
    Serial.print("[WebServiceClient] error: ");
    Serial.println(lastError);
    return false;
  }

  HTTPClient http;
  http.setTimeout(timeoutMs);
  http.begin(url);
  http.addHeader("Content-Type", "application/json");

  String jsonPayload = "{\"aluno_ra\":\"" + local + "\", \"carteirinha_uid\":\"" + uid + "\"}";
  Serial.print("[WebServiceClient] payload: ");
  Serial.println(jsonPayload);
  httpCode = http.POST(jsonPayload);
  Serial.print("[WebServiceClient] httpCode: ");
  Serial.println(httpCode);
  lastResponse = http.getString();
  Serial.print("[WebServiceClient] response: ");
  Serial.println(lastResponse);

  if (httpCode <= 0) {
    lastError = "HTTP POST failed";
    Serial.print("[WebServiceClient] error: ");
    Serial.println(lastError);
    http.end();
    return false;
  }

  if (httpCode < 200 || httpCode >= 300) {
    lastError = "HTTP error status";
    Serial.print("[WebServiceClient] error: ");
    Serial.println(lastError);
    http.end();
    return false;
  }

  http.end();
  Serial.println("[WebServiceClient] sendUid() ok");
  return true;
}

bool WebServiceClient::sendCadastro(const String& uid, const String& nome, const String& local, int& httpCode) {
  Serial.println("[WebServiceClient] sendCadastro()");
  Serial.print("[WebServiceClient] uid: ");
  Serial.println(uid);
  Serial.print("[WebServiceClient] nome: ");
  Serial.println(nome);
  Serial.print("[WebServiceClient] local: ");
  Serial.println(local);
  Serial.print("[WebServiceClient] url: ");
  Serial.println(url);
  Serial.print("[WebServiceClient] timeoutMs: ");
  Serial.println(timeoutMs);

  lastError = "";
  lastResponse = "";
  httpCode = -1;

  if (WiFi.status() != WL_CONNECTED) {
    lastError = "WiFi not connected";
    Serial.print("[WebServiceClient] error: ");
    Serial.println(lastError);
    return false;
  }

  HTTPClient http;
  http.setTimeout(timeoutMs);
  http.begin(url);
  http.addHeader("Content-Type", "application/json");

  String jsonPayload = "{\"aluno_ra\":\"" + nome + "\", \"carteirinha_uid\":\"" + uid + "\"}";
  Serial.print("[WebServiceClient] payload: ");
  Serial.println(jsonPayload);
  httpCode = http.POST(jsonPayload);
  Serial.print("[WebServiceClient] httpCode: ");
  Serial.println(httpCode);
  lastResponse = http.getString();
  Serial.print("[WebServiceClient] response: ");
  Serial.println(lastResponse);

  if (httpCode <= 0) {
    lastError = "HTTP POST failed";
    Serial.print("[WebServiceClient] error: ");
    Serial.println(lastError);
    http.end();
    return false;
  }

  if (httpCode < 200 || httpCode >= 300) {
    lastError = "HTTP error status";
    Serial.print("[WebServiceClient] error: ");
    Serial.println(lastError);
    http.end();
    return false;
  }

  http.end();
  Serial.println("[WebServiceClient] sendCadastro() ok");
  return true;
}

const String& WebServiceClient::getLastError() const {
  Serial.println("[WebServiceClient] getLastError()");
  Serial.print("[WebServiceClient] lastError: ");
  Serial.println(lastError);
  return lastError;
}

const String& WebServiceClient::getLastResponse() const {
  Serial.println("[WebServiceClient] getLastResponse()");
  Serial.print("[WebServiceClient] lastResponse: ");
  Serial.println(lastResponse);
  return lastResponse;
}
