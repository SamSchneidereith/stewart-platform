#include "ControlTask.h"
#include <Arduino.h>
#include "rtos_config.h"
#include "StewartPlatform.h"
#include "PoseMailbox.h"
#include "motion.h"

volatile uint32_t maxExecUs = 0;

void controlTask(void *arg){
    ControlContext* ctx = static_cast<ControlContext*>(arg);
    StewartPlatform* platform = ctx->platform;
    PoseMailbox* mailbox = ctx->mailbox;

    TickType_t lastWake = xTaskGetTickCount();
    Pose target = NEUTRAL;

    for(;;){
        mailbox->latest(target);

        uint32_t t0 = micros();
        platform->setPose(target);
        uint32_t elapsed = micros() - t0;
        if (elapsed > maxExecUs) maxExecUs = elapsed;
        
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(PERIOD));
    }
}