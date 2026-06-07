#pragma once
#include <cstdint>

constexpr float SERVO_MIN_ANGLE = -45.0f;
constexpr float SERVO_MAX_ANGLE =  45.0f;

struct ServoConfig
{
    uint8_t channel;

    int minPulse; // at + 90deg
    int maxPulse; // at - 90deg
    bool inverted; // If horn is mirrored
};

constexpr ServoConfig SERVO_CONFIGS[6] = {
    // Found experimentally
    {0, 450, 2400, true},
    {1, 400, 2400, false},
    {2, 430, 2400, true},
    {3, 420, 2350, false},
    {4, 550, 2490, true},
    {5, 400, 2300, false},
};