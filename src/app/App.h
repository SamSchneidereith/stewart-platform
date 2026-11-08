#pragma once
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "StewartPlatform.h"
#include "PoseMailbox.h"
#include "ControlTask.h"
#include "SequencerTask.h"

class App {
public:
    App();
    bool init();
    bool sleep();
    
private:
    StewartPlatform _platform;
    PoseMailbox _mailbox;
    TaskHandle_t _reporterHandle = nullptr;
    ControlContext _controlCtx;
    SequencerContext _seqCtx;
};