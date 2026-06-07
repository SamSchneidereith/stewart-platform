#pragma once
#include <Arduino.h>

namespace i2c 
{
    bool init(int sdaPin, int sclPin, uint32_t frequency = 400000);

    bool writeByte(uint8_t addr, uint8_t reg, uint8_t data);

    bool readByte(u_int8_t addr, uint8_t reg, uint8_t &data);
}