#ifndef UIDCHECKTASK_H
#define UIDCHECKTASK_H

#include <vector>
#include <string>

extern std::vector<std::string> allowedUIDs;
extern QueueHandle_t uidQueue;
extern QueueHandle_t resultQueue;

struct UidRequest {
  char uid[20];
};

void createUidCheckTask();

#endif