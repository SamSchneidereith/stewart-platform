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
    setPose(_currentPose);
    return true;
}

bool StewartPlatform::sleep() {
    setPose({0, 0, 0.175f, 0, 0, 0});
    setLegAngles({0,0,0,0,0,0});
    return true;
}

bool StewartPlatform::setPose(const Pose& target) {        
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
        pose.yaw
    );

    Vec3 T = {
        pose.x,
        pose.y,
        pose.z
    };

    for (int i = 0; i < 6; i++) {

        // Target platform joint in world coordinates
        Vec3 P = R * _geometry.platformJoints[i] + T;

        // Servo axle center
        Vec3 C = _geometry.baseJoints[i];

        // Vector from servo axle to platform joint
        Vec3 d = P - C;

        // Calculate radial and tangential directions
        Vec3 radial = Vec3{C.x, C.y, 0.0f}.normalized();

        Vec3 tangential = Vec3{-radial.y, radial.x, 0.0f};

        if (_servos[i]._inverted) {
            tangential = Vec3{radial.y, -radial.x, 0.0f};
        }

        // Analytical equation:
        // a*cos(theta) + b*sin(theta) = c

        float a = 2.0f * HORN_LENGTH * d.dot(tangential);
        float b = 2.0f * HORN_LENGTH * d.z;

        float c = d.dot(d)
                + HORN_LENGTH * HORN_LENGTH
                - ROD_LENGTH * ROD_LENGTH;

        // Magnitude of the sinusoidal equation
        float magnitude = sqrtf(a * a + b * b);

        // Degenerate configuration
        if (magnitude < 1e-9f) {
            logger::error("IK - Degenerate configuration", i + 1);
            return false;
        }

        // Reachability check
        float ratio = c / magnitude;

        if (fabsf(ratio) > 1.0f + 1e-6f) {
            logger::error("IK - Unreachable leg", i + 1);
            return false;
        }

        // Protect against floating-point rounding errors
        ratio = constrain(ratio, -1.0f, 1.0f);

        // Calculate both analytical solutions
        float phi = atan2f(b, a);
        float alpha = acosf(ratio);

        float theta1 = (phi + alpha) * 180.0f / M_PI;
        float theta2 = (phi - alpha) * 180.0f / M_PI;

        // Check servo angle limits
        bool valid1 =
            theta1 >= SERVO_MIN_ANGLE &&
            theta1 <= SERVO_MAX_ANGLE;

        bool valid2 =
            theta2 >= SERVO_MIN_ANGLE &&
            theta2 <= SERVO_MAX_ANGLE;

        if (!valid1 && !valid2) {
            logger::error("IK - No valid servo angle", i + 1);
            return false;
        }

        // Select valid solution.
        // Prefer the solution closest to the current servo angle
        // to maintain continuity between consecutive poses.
        float selectedAngle;

        if (valid1 && valid2) {
            float error1 = fabsf(theta1 - _currentAngles.angles[i]);
            float error2 = fabsf(theta2 - _currentAngles.angles[i]);

            selectedAngle = (error1 <= error2) ? theta1 : theta2;
        }
        else {
            selectedAngle = valid1 ? theta1 : theta2;
        }

        out.angles[i] = selectedAngle;
    }

    return true;
}

bool StewartPlatform::inverseKinematics_num(const Pose& pose, ServoAngles& out)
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