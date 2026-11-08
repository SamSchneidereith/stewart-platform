#include "SequencerTask.h"
#include <stdint.h>
#include <Arduino.h>
#include "rtos_config.h"
#include "PoseMailbox.h"
#include "interpolate.h"
#include "motion.h"
#include "logger.h"

static Pose seqPose = NEUTRAL;
static void moveTo(PoseMailbox& mailbox, const Pose& target, uint32_t durationMs){
    int steps = max((int)(durationMs / PERIOD), 1);
    TickType_t lastWake = xTaskGetTickCount();
    Pose start = seqPose, pose;

    for (int i = 1; i <= steps; i++) {
        pose = quinticInterp(start, target, (float)i/steps);
        mailbox.post(pose);
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(20));
    }
    seqPose = target;
}

void sequencerTask(void *arg){
    SequencerContext* ctx = static_cast<SequencerContext*>(arg);
    PoseMailbox& mailbox = *ctx->mailbox;
    TaskHandle_t reporter = ctx->reporter;

    // PoseMailbox& mailbox = *static_cast<PoseMailbox*>(arg);

    float delta_pos = 0.045f;  // m
    float delta_ang = 0.20f;   // rad
    uint32_t dt = 800; //move time for each pose [ms]

    moveTo(mailbox, NEUTRAL, 2000);
 
    uint32_t t0 = millis();
    moveTo(mailbox, {0.0f, 0.0f, 0.162f, 0.0f, 0.0f, 0.0f}, dt);
    logger::debug("Time elapsed (millis)", millis() - t0);
    moveTo(mailbox, {0.0f, 0.0f, 0.190f, 0.0f, 0.0f, 0.0f}, dt);
    moveTo(mailbox, NEUTRAL, dt);
   
    moveTo(mailbox, { delta_pos, 0.0f, NEUTRAL.z, 0.0f, 0.0f, 0.0f}, dt);
    moveTo(mailbox, {-delta_pos, 0.0f, NEUTRAL.z, 0.0f, 0.0f, 0.0f}, dt);
    moveTo(mailbox, NEUTRAL, dt);
 
    moveTo(mailbox, {0.0f,  delta_pos, NEUTRAL.z, 0.0f, 0.0f, 0.0f}, dt);
    moveTo(mailbox, {0.0f, -delta_pos, NEUTRAL.z, 0.0f, 0.0f, 0.0f}, dt);
    moveTo(mailbox, NEUTRAL, dt);


    moveTo(mailbox, {0.0f, 0.0f, NEUTRAL.z,  delta_ang, 0.0f, 0.0f}, dt);
    moveTo(mailbox, {0.0f, 0.0f, NEUTRAL.z, -delta_ang, 0.0f, 0.0f}, dt);
    moveTo(mailbox, NEUTRAL, dt);

    moveTo(mailbox, {0.0f, 0.0f, NEUTRAL.z, 0.0f,  delta_ang, 0.0f}, dt);
    moveTo(mailbox, {0.0f, 0.0f, NEUTRAL.z, 0.0f, -delta_ang, 0.0f}, dt);
    moveTo(mailbox, NEUTRAL, dt);

    moveTo(mailbox, {0.0f, 0.0f, NEUTRAL.z, 0.0f, 0.0f,  1.5f*delta_ang}, dt);
    moveTo(mailbox, {0.0f, 0.0f, NEUTRAL.z, 0.0f, 0.0f, -1.5f*delta_ang}, dt);
    moveTo(mailbox, NEUTRAL, dt);

    logger::info("Sequence done");
    xTaskNotifyGive(reporter);
    vTaskDelete(nullptr);
}