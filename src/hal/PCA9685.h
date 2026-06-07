#pragma once
#include <Arduino.h>

class PCA9685
{
public:
    PCA9685();

    bool init(uint8_t adress);
    void setPWMFreq(float freq);
    void setPWM(uint8_t channel, uint16_t on, uint16_t off);
    void setPulseWidth(uint8_t channel, uint16_t pulse_us);

private:
    uint8_t _addr;

    static constexpr uint32_t _oscClock = 25000000; // 25 MHz internal oscillator
    static constexpr uint16_t _pwmResolution = 4096;
};