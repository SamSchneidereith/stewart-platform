#include "StewartGeometry.h"
#include "StewartConfig.h"

StewartGeometry StewartGeometry::fromConfig(){
    StewartGeometry g;
    g.rodLength = ROD_LENGTH;
    g.hornLength = HORN_LENGTH;

    for (int i = 0; i < 6; i++) {
        g.baseJoints[i]     = BASE_JOINTS[i];
        g.platformJoints[i] = PLATFORM_JOINTS[i];
    }

    return g;
}