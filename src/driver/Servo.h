#pragma once
#include <Arduino.h>
#include "PCA9685.h"

class Servo
{
public:
    Servo();
    void attach(PCA9685 &pca, uint8_t channel, uint16_t minPulse, uint16_t maxPulse, bool inverted = false);
    void setAngle(float angle);

    uint16_t _minPulse;
    uint16_t _maxPulse;
    uint16_t _centerPulse;

    bool _inverted;

private:
    void setPulse(float pulse);
    
    PCA9685* _pca;
    uint8_t  _channel;
};