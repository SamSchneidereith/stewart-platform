#pragma once
#include <Arduino.h>
#include "i2c.h"
#include "PCA9685.h"
#include "Servo.h"
#include "Pose.h"
#include "StewartGeometry.h"
#include "linalg.h"

struct ServoAngles{
    float angles[6];
};

class StewartPlatform{
public:
    StewartPlatform();
    bool init();
    bool sleep();
    bool setPose(const Pose& pose);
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
    bool inverseKinematics_num(const Pose& pose, ServoAngles& outAngles);
    static Vec3 computeHornTip(const Vec3& servoCenter , float angle, bool servoInverted);
};

