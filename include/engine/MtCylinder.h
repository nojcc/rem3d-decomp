#ifndef ENGINE_MT_CYLINDER_H
#define ENGINE_MT_CYLINDER_H

#include "engine/MtVector.h"

// The ends of the axis and the radius. The radius's name follows the capsule's; set's name is ours.
struct MtCylinder {
    MtVector3 p0, p1;
    f32 r;
    MtCylinder() {
    }
    MtCylinder(const MtVector3& a, const MtVector3& b, f32 radius) : p0(a), p1(b), r(radius) {
    }
    void set(const MtVector3& a, const MtVector3& b, f32 radius) {
        p0 = a;
        p1 = b;
        r = radius;
    }
    // The box around the cylinder.
    void FUN_006b0844(MtAABB* box) const;

    // Probably whether the position is inside the cylinder.
    static bool FUN_001bddc0(const MtCylinder& cylinder, const MtVector3& pos);
};

#endif
