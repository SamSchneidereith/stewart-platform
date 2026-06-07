#include "i2c.h"
#include <Wire.h>

bool i2c::init(int sdaPin, int sclPin, uint32_t frequency) {
    Wire.begin(sdaPin, sclPin, frequency);
    return true;
}

bool i2c::writeByte(uint8_t addr, uint8_t reg, uint8_t data) {
    Wire.beginTransmission(addr);
    Wire.write(reg);
    Wire.write(data);

    return Wire.endTransmission() == 0;
}

bool i2c::readByte(uint8_t addr, uint8_t reg, uint8_t &data) {
    Wire.beginTransmission(addr);
    Wire.write(reg);

    if(Wire.endTransmission(false) != 0)
        return false;

    if(Wire.requestFrom(addr, (uint8_t)1) != 1)
        return false;

    data = Wire.read();
    return true;
}