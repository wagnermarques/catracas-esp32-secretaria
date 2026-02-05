#ifndef WEBSERVICECLIENT_H
#define WEBSERVICECLIENT_H

#include <Arduino.h>

class WebServiceClient {
  public:
    WebServiceClient(const char* url, uint16_t timeoutMs = 8000);
    bool sendUid(const String& uid, const String& local, int& httpCode);
    bool sendCadastro(const String& uid, const String& nome, const String& local, int& httpCode);
    const String& getLastError() const;
    const String& getLastResponse() const;

  private:
    const char* url;
    uint16_t timeoutMs;
    String lastError;
    String lastResponse;
};

#endif
