#ifndef ENGINE_MT_CAPSULE_H
#define ENGINE_MT_CAPSULE_H

#include "engine/MtVector.h"

// The ends of the axis and the radius. The members' names are the property labels; set's name is ours.
struct MtCapsule {
    MtVector3 p0, p1;
    f32 r;
    MtCapsule() {
    }
    MtCapsule(const MtVector3& a, const MtVector3& b, f32 radius) : p0(a), p1(b), r(radius) {
    }
    void set(const MtVector3& a, const MtVector3& b, f32 radius) {
        p0 = a;
        p1 = b;
        r = radius;
    }
    // Probably whether the position is inside the capsule.
    static bool FUN_001c62f4(const MtCapsule& capsule, const MtVector3& pos);
};

#endif
