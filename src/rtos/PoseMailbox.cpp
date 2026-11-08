#include "PoseMailbox.h"
#include <Arduino.h>
#include "Pose.h"


bool PoseMailbox::init() {
    _queue = xQueueCreate(1, sizeof(Pose));
    return _queue != nullptr;
}

void PoseMailbox::post(const Pose& pose) {
    if (_queue == nullptr) return;
    xQueueOverwrite(_queue, &pose);
}

bool PoseMailbox::latest(Pose& out) const {
    if (_queue == nullptr) return false;
    return xQueuePeek(_queue, &out, 0) == pdTRUE;
}