#pragma once
#include "StewartPlatform.h"
#include <Arduino.h>

class App {
public:
    App();
    bool init();
    bool sleep();
    void allDOF();
    void flatPrecession(uint32_t duration);
    void angledPrecession(uint32_t duration);
    void setPose(Pose pose);
    void setLegAngles(ServoAngles angles);
    
private:
    StewartPlatform _platform;
};