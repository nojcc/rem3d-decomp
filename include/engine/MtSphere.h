#ifndef ENGINE_MT_SPHERE_H
#define ENGINE_MT_SPHERE_H

#include "engine/MtVector.h"

// A sphere: probably, as what fills one is a unit asked for its bounds. The names of the members are ours.
struct MtSphere {
    MtFloat3 pos;
    f32 r;

    void set(const MtVector3& center, const f32& radius) {
        pos = center;
        r = radius;
    }
};

#endif
