#ifndef LOGTASK_H
#define LOGTASK_H

extern QueueHandle_t logQueue;

#define MAX_LOG_MSG_LEN 100

struct LogMessage {
  char msg[MAX_LOG_MSG_LEN];
};

void createLogTask();
void sendLogMessage(const char* message);

#endif