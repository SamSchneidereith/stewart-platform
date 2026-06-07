#pragma once
#include "linalg.h"

struct StewartGeometry
{
    float rodLength;
    float hornLength;

    Vec3 baseJoints[6];
    Vec3 platformJoints[6];

    static StewartGeometry fromConfig();
};