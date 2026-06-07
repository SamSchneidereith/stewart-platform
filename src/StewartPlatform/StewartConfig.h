#pragma once
#include "linalg.h"
#include <Arduino.h>

constexpr uint8_t I2C_SDA_PIN = 21;
constexpr uint8_t I2C_SCL_PIN = 22;
constexpr uint8_t PCA_ADDR    = 0x40;
constexpr float PWM_FREQ = 50.0f;
constexpr float SERVO_UPDATE_MS = 1000.0f / PWM_FREQ;  // 50hz, matches PCA9685 PWM frequency
constexpr float ROD_LENGTH    = 0.19f; // rod + rod end
constexpr float HORN_LENGTH   = 0.03f;
constexpr float SERVO_RAD     = 0.08643f + (0.0047f / 2.0f);
constexpr float SERVO_HEIGHT_BELOW_BASE = -0.019f;
constexpr float PLATFORM_JOINT_RAD = 0.07289f + 0.0047f / 2.0f;
constexpr float PLATFORM_JOINT_HEIGHT_BELOW_PLATFORM = -0.0025f;
constexpr float SERVO_MOUNT_ANGLES[6] = {
    15.0f*M_PI/12.0f,
    17.0f*M_PI/12.0f,
    23.0f*M_PI/12.0f,
    1.0f*M_PI/12.0f,
    7.0f*M_PI/12.0f,
    9.0f*M_PI/12.0f
};

const Vec3 BASE_JOINTS[6] = {
    {SERVO_RAD*cosf(SERVO_MOUNT_ANGLES[0]), SERVO_RAD*sinf(SERVO_MOUNT_ANGLES[0]), SERVO_HEIGHT_BELOW_BASE}, // Servo 1
    {SERVO_RAD*cosf(SERVO_MOUNT_ANGLES[1]), SERVO_RAD*sinf(SERVO_MOUNT_ANGLES[1]), SERVO_HEIGHT_BELOW_BASE}, // Servo 2
    {SERVO_RAD*cosf(SERVO_MOUNT_ANGLES[2]), SERVO_RAD*sinf(SERVO_MOUNT_ANGLES[2]), SERVO_HEIGHT_BELOW_BASE}, // Servo 3
    {SERVO_RAD*cosf(SERVO_MOUNT_ANGLES[3]), SERVO_RAD*sinf(SERVO_MOUNT_ANGLES[3]), SERVO_HEIGHT_BELOW_BASE}, // Servo 4
    {SERVO_RAD*cosf(SERVO_MOUNT_ANGLES[4]), SERVO_RAD*sinf(SERVO_MOUNT_ANGLES[4]), SERVO_HEIGHT_BELOW_BASE}, // Servo 5
    {SERVO_RAD*cosf(SERVO_MOUNT_ANGLES[5]), SERVO_RAD*sinf(SERVO_MOUNT_ANGLES[5]), SERVO_HEIGHT_BELOW_BASE}, // Servo 6
};

const Vec3 PLATFORM_JOINTS[6] = {
    {SERVO_RAD*cosf(13*M_PI/12), SERVO_RAD*sinf(13*M_PI/12), PLATFORM_JOINT_HEIGHT_BELOW_PLATFORM}, // Servo 1
    {SERVO_RAD*cosf(19*M_PI/12), SERVO_RAD*sinf(19*M_PI/12), PLATFORM_JOINT_HEIGHT_BELOW_PLATFORM}, // Servo 2
    {SERVO_RAD*cosf(21*M_PI/12), SERVO_RAD*sinf(21*M_PI/12), PLATFORM_JOINT_HEIGHT_BELOW_PLATFORM}, // Servo 3
    {SERVO_RAD*cosf( 3*M_PI/12), SERVO_RAD*sinf( 3*M_PI/12), PLATFORM_JOINT_HEIGHT_BELOW_PLATFORM}, // Servo 4
    {SERVO_RAD*cosf( 5*M_PI/12), SERVO_RAD*sinf( 5*M_PI/12), PLATFORM_JOINT_HEIGHT_BELOW_PLATFORM}, // Servo 5
    {SERVO_RAD*cosf(11*M_PI/12), SERVO_RAD*sinf(11*M_PI/12), PLATFORM_JOINT_HEIGHT_BELOW_PLATFORM}, // Servo 6
};

