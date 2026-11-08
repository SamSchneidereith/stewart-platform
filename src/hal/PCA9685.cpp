#include "PCA9685.h"
#include <Arduino.h>
#include "i2c.h"
#include "logger.h" // DEBUG

constexpr uint8_t MODE1     = 0x00;
constexpr uint8_t PRESCALE  = 0xFE;

constexpr uint8_t LED0_ON_L  = 0x06;
constexpr uint8_t LED0_ON_H  = 0x07;
constexpr uint8_t LED0_OFF_L = 0x08;
constexpr uint8_t LED0_OFF_H = 0x09;

PCA9685::PCA9685(){
    _addr = 0x40;
}

bool PCA9685::init(uint8_t address) {
    _addr = address;

    //reset MODE1 register
    i2c::writeByte(_addr, MODE1, 0x00);
    delay(10);

    // Debug
    uint8_t verify;
    i2c::readByte(_addr, PRESCALE, verify);
    
    return true;
}

void PCA9685::setPWMFreq(float freq) {
    float prescaleVal = 25000000.0; //25 MHz oscillator

    prescaleVal /= 4096.0;
    prescaleVal /= freq;
    prescaleVal -= 1.0;
    uint8_t prescale = static_cast<uint8_t>(prescaleVal + 0.5);

    uint8_t oldMode;
    i2c::readByte(_addr, MODE1, oldMode);
    
    uint8_t sleepMode = (oldMode & 0x7F) | 0x10;    // set sleep bit, clear restart
    i2c::writeByte(_addr, MODE1, sleepMode);        // go to sleep
    delay(5);
    i2c::writeByte(_addr, PRESCALE, prescale);      // set prescaler
    i2c::writeByte(_addr, MODE1, oldMode);          // wake up
    delay(5);
    i2c::writeByte(_addr, MODE1, oldMode | 0xA0);   // restart PWM
}

void PCA9685::setPWM(uint8_t channel, uint16_t on, uint16_t off) {
    uint8_t reg = LED0_ON_L + (4 * channel);

    i2c::writeByte(_addr, reg,     on & 0xFF);  // LED_ON_L
    i2c::writeByte(_addr, reg + 1, on >> 8);    // LED_ON_H

    i2c::writeByte(_addr, reg + 2, off & 0xFF); // LED_OFF_L
    i2c::writeByte(_addr, reg + 3, off >> 8);   // LED_OFF_H
}

void PCA9685::setPulseWidth(uint8_t channel, uint16_t pulse_us) {
    uint16_t counts = (pulse_us * 4096) / 20000; // 50 Hz signal -> 20000 us period
    setPWM(channel, 0, counts);
}