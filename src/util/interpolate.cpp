#include "interpolate.h"

Pose quinticInterp(const Pose& a, const Pose& b, float tau){
    // tau is the normalized time var [0 1]
    float s = tau*tau*tau*(10 - 15*tau + 6*tau*tau);
    return {
        a.x     + (b.x     - a.x)     * s,
        a.y     + (b.y     - a.y)     * s,
        a.z     + (b.z     - a.z)     * s,
        a.roll  + (b.roll  - a.roll)  * s,
        a.pitch + (b.pitch - a.pitch) * s,
        a.yaw   + (b.yaw   - a.yaw)   * s
    };
}

Pose linearInterp(const Pose& a, const Pose& b, float tau) {
    // tau is the normalized time var [0 1]
    return {
        a.x     + (b.x     - a.x)     * tau,
        a.y     + (b.y     - a.y)     * tau,
        a.z     + (b.z     - a.z)     * tau,
        a.roll  + (b.roll  - a.roll)  * tau,
        a.pitch + (b.pitch - a.pitch) * tau,
        a.yaw   + (b.yaw   - a.yaw)   * tau
    };
}