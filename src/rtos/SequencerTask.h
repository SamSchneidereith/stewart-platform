#pragma once
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

class PoseMailbox;

struct SequencerContext {
    PoseMailbox*  mailbox;     // forward-declare PoseMailbox in this header
    TaskHandle_t  reporter;    // include the FreeRTOS header that defines TaskHandle_t
};

void sequencerTask(void *arg);