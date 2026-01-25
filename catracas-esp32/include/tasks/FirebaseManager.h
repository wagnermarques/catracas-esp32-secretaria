#ifndef FIREBASEMANAGER_H
#define FIREBASEMANAGER_H

#include <Firebase_ESP_Client.h>

class FirebaseManager {
public:
  FirebaseManager();
  void init();
  bool sendLogToFirestore(const String& logLine);
private:
  FirebaseData fbdo;
  FirebaseAuth auth;
  FirebaseConfig config;
  String client_email;
  String project_id;
  String private_key;
  String parseField(const String& logLine, int fieldIndex);
};

#endif