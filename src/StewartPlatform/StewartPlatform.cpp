#include "StewartPlatform.h"
#include "StewartConfig.h"
#include "ServoConfig.h"
#include "linalg.h"
#include "logger.h"
#include <Arduino.h>


StewartPlatform::StewartPlatform() {
}

bool StewartPlatform::init() {
    _geometry = StewartGeometry::fromConfig();
    
    if (!i2c::init(I2C_SDA_PIN, I2C_SCL_PIN))
        return false;

    if (!_pca.init(PCA_ADDR))
        return false;

    _pca.setPWMFreq(PWM_FREQ);

    for(int i = 0; i < 6; i++) {
        _servos[i].attach(
            _pca, 
            SERVO_CONFIGS[i].channel, 
            SERVO_CONFIGS[i].minPulse, 
            SERVO_CONFIGS[i].maxPulse,
            SERVO_CONFIGS[i].inverted
        );
    }

    _currentPose = {0.0f, 0.0f, 0.175f, 0.0f, 0.0f, 0.0f};
    setPose(_currentPose, 1000);
    return true;
}

bool StewartPlatform::sleep() {
    setPose({0, 0, 0.175f, 0, 0, 0}, 1000);
    setLegAngles({0,0,0,0,0,0});
    return true;
}

bool StewartPlatform::setPose(const Pose& target, float durationMs) {
    int steps = (int)(durationMs / SERVO_UPDATE_MS);
    steps = max(steps, 1);  // at least one step
    
    for (int i = 1; i <= steps; i++) {
        float t_linear = (float)i / steps;  // 0 → 1, scaled by speed
        float t_quintic = quintic(t_linear);
        
        Pose interpolated = lerpPose(_currentPose, target, t_quintic);
        
        ServoAngles angles;
        if (!inverseKinematics(interpolated, angles)) {
            logger::error("setPose: unreachable pose encountered at t", t_quintic);
            return false;  // hit unreachable mid-move
        }
        setLegAngles(angles);
        _currentPose = interpolated;
        delay((int)SERVO_UPDATE_MS);  // 50hz update rate
    }
    
    _currentPose = target;
    return true;
}

bool StewartPlatform::setPoseImmediate(const Pose& target) {        
    ServoAngles angles;
    if (!inverseKinematics(target, angles)) {
        logger::error("setPose: unreachable pose encountered");
        return false;
    }
    setLegAngles(angles);
    _currentPose = target;
    return true;
}

void StewartPlatform::setLegAngles(const ServoAngles& angles) {
    for (int i = 0; i < 6; i++) {
        _servos[i].setAngle(angles.angles[i]);
        _currentAngles.angles[i] = angles.angles[i];
    }
}

bool StewartPlatform::inverseKinematics(const Pose& pose, ServoAngles& out)
{
    Mat3 R = Mat3::fromEuler(
        pose.roll,
        pose.pitch,
        pose.yaw);

    Vec3 T = {
        pose.x,
        pose.y,
        pose.z
    };

    for (int i = 0; i < 6; i++) {
        Vec3 P = R * _geometry.platformJoints[i] + T;

        float bestAngle;
        float bestError = 1e9;

        float stepSize = 0.1f; // deg
        float epsilon = 0.005f; // tolerance in mm 
        for (float theta = SERVO_MIN_ANGLE; theta <= SERVO_MAX_ANGLE; theta += stepSize) {
            Vec3 hornTip = computeHornTip(_geometry.baseJoints[i], theta, _servos[i]._inverted);
            float error = fabsf((P - hornTip).length() - ROD_LENGTH);
            if (error < bestError) {
                bestError = error;
                bestAngle = theta;
            }
        }

        if (bestError > epsilon) {
            logger::error("IK - Could not attach servo", i + 1);
            // logger::error("Error", bestError);
            return false;
        }

        out.angles[i] = bestAngle;
        // logger::debug("Angle", bestAngle);
    }

    return true;
}

Pose StewartPlatform::lerpPose(const Pose& a, const Pose& b, float t) {
    return {
        a.x     + (b.x     - a.x)     * t,
        a.y     + (b.y     - a.y)     * t,
        a.z     + (b.z     - a.z)     * t,
        a.roll  + (b.roll  - a.roll)  * t,
        a.pitch + (b.pitch - a.pitch) * t,
        a.yaw   + (b.yaw   - a.yaw)   * t
    };
}

Vec3 StewartPlatform::computeHornTip(const Vec3& servoCenter, float angleDeg, bool servoInverted) {
    // servoCenter is 3D vector of servo axle, angle is the horn angle
    float angleRad = angleDeg * M_PI/180.0f;
    
    Vec3 radial =
        Vec3{
            servoCenter.x,
            servoCenter.y,
            0.0f
        }.normalized();

    Vec3 tangential = Vec3{-radial.y, radial.x, 0.0f};
    if (servoInverted) {
        tangential = Vec3{radial.y, -radial.x, 0.0f};
    }

    return servoCenter
         + tangential * (HORN_LENGTH * cosf(angleRad))
         + Vec3{0,0,1} * (HORN_LENGTH * sinf(angleRad));
}

float StewartPlatform::quintic(float t) {
    return t * t * t * (t * (6.0f * t - 15.0f) + 10.0f);
}