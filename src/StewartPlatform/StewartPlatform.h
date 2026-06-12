#pragma once
#include <Arduino.h>
#include "i2c.h"
#include "PCA9685.h"
#include "Servo.h"
#include "StewartGeometry.h"
#include "linalg.h"

struct Pose{
    float x;
    float y;
    float z;
    float roll;
    float pitch;
    float yaw;
};

struct ServoAngles{
    float angles[6];
};

class StewartPlatform{
public:
    StewartPlatform();
    bool init();
    bool sleep();
    bool setPose(const Pose& pose, float durationMs);
    bool setPoseImmediate(const Pose& pose);
    void setLegAngles(const ServoAngles& angles);

private:
    PCA9685 _pca;
    Servo _servos[6];

    StewartGeometry _geometry;
    Pose _currentPose;
    Pose _targetPose;
    ServoAngles _currentAngles;
    ServoAngles _targetAngles;

    bool inverseKinematics(const Pose& pose, ServoAngles& outAngles);
    static Vec3 computeHornTip(const Vec3& servoCenter , float angle, bool servoInverted);
    static Pose lerpPose(const Pose& a, const Pose& b, float t);
    static float quintic(float t);
};

