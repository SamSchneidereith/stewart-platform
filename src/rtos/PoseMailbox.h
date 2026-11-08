#pragma once
#include <Arduino.h>
#include "Pose.h"


class PoseMailbox{
public:
    bool init();                    // creates the queue; false if creation failed
    void post(const Pose& pose);    // overwrite the mailbox with the newest pose
    bool latest(Pose& out) const;   // peek without removing; false if empty

private:
    QueueHandle_t _queue = nullptr;
};