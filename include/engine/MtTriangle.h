#ifndef ENGINE_MT_TRIANGLE_H
#define ENGINE_MT_TRIANGLE_H

#include "engine/MtVector.h"

// Three corners. The name follows the executable's type name, triangle; the members' names are the property
// labels.
struct MtTriangle {
    MtVector3 p0, p1, p2;

    MtTriangle() {
    }
    MtTriangle(const MtVector3& a, const MtVector3& b, const MtVector3& c) : p0(a), p1(b), p2(c) {
    }
    // Probably whether the position lies on the triangle, within the tolerance; what the flag asks for is not known.
    static bool FUN_001bfdc0(const MtTriangle& triangle, const MtVector3& pos, f32 tolerance, bool unk);
};

#endif
