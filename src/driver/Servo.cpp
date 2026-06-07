#include "Servo.h"
#include "PCA9685.h"
#include <Arduino.h>

#include "logger.h"

Servo::Servo(){}

void Servo::attach(PCA9685 &pca, uint8_t channel, uint16_t minPulse, uint16_t maxPulse, bool inverted){
    _pca = &pca;
    _channel = channel;
    _minPulse = minPulse;
    _maxPulse = maxPulse;
    _inverted = inverted;
}

void Servo::setAngle(float angle){
    if(_inverted)
        angle = -1.0f*angle;
    
    float t = (angle + 90) / 180;
    uint16_t pulse =  _minPulse + (_maxPulse - _minPulse) * t;

    _pca->setPulseWidth(_channel, pulse);
}

void Servo::setPulse(float pulse){
    _pca->setPulseWidth(_channel, pulse);
}