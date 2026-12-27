#ifndef ENGINE_MT_SPHERE_H
#define ENGINE_MT_SPHERE_H

#include "engine/MtVector.h"

// A sphere: probably, as what fills one is a unit asked for its bounds. The names of the members and of their accessors
// are ours.
struct MtSphere {
    MtFloat3 pos;
    f32 r;

    MtSphere() {
    }
    MtSphere(const MtSphere& s) {
        pos.x = s.pos.x;
        pos.y = s.pos.y;
        pos.z = s.pos.z;
        r = s.r;
    }
    void set(const MtVector3& center, const f32& radius) {
        pos = center;
        r = radius;
    }
    // pos as a vector: its w is whatever follows.
    MtVector3 getPos() const {
        return reinterpret_cast<const MtVector3&>(pos);
    }
    // Probably whether the position is inside the sphere.
    static bool FUN_001c5360(const MtSphere& sphere, const MtVector3& pos);
};

#endif
