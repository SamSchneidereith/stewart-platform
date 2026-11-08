#pragma once

class StewartPlatform;
class PoseMailbox;

struct ControlContext {
    StewartPlatform* platform;
    PoseMailbox*     mailbox;
};

void controlTask(void *arg);