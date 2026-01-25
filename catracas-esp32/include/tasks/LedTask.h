#ifndef LEDTASK_H
#define LEDTASK_H

enum LedCommand { READING, GRANTED, DENIED };

extern QueueHandle_t ledQueue;

void createLedTask();
void sendLedCommand(LedCommand cmd);

#endif