#include "App.h"
#include <Arduino.h>
#include "rtos_config.h"
#include "ControlTask.h"
#include "SequencerTask.h"
#include "ReporterTask.h"
#include "PoseMailbox.h"
#include "motion.h"
#include "logger.h"




App::App(){}

bool App::init(){
    if (!_platform.init()) {
        logger::error("Platform init failed");
        return false;
    }

    _mailbox.init();
    _controlCtx = {&_platform, &_mailbox};
    xTaskCreatePinnedToCore(
        controlTask,            // function
        "control",              // name (shows up in debug tools)
        STACK_SIZE,             // stack size in bytes on ESP32
        &_controlCtx,           // argument passed to the task
        PRIORITY_CONTROL_TASK,  // priority (higher number = higher priority)
        nullptr,                // handle (not needed yet)
        CORE                    // core (Arduino's loop() also runs on core 1)
    );

    xTaskCreatePinnedToCore(
        reporterTask,           // function
        "reporter",             // name
        STACK_SIZE,             // stack size in bytes on ESP32
        nullptr,                // argument passed to the task
        PRIORITY_REPORTER_TASK, // priority
        &_reporterHandle,        // handle
        CORE                    // core
    );

    _seqCtx = {&_mailbox, _reporterHandle};
    xTaskCreatePinnedToCore(
        sequencerTask,          // function
        "sequence",             // name
        STACK_SIZE,             // stack size in bytes on ESP32
        &_seqCtx,               // argument passed to the task
        PRIORITY_SEQUENCER_TASK,// priority
        nullptr,                // handle
        CORE                    // core
    );
    return true;
}

bool App::sleep(){
    _mailbox.post(NEUTRAL);
    if (!_platform.sleep()){
        return false;
    }
    return true;
}