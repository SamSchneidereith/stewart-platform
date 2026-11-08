#pragma once
#include <Pose.h>

Pose quinticInterp(const Pose& a, const Pose& b, float tau);
Pose linearInterp(const Pose& a, const Pose& b, float tau);