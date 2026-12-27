#ifndef ENGINE_MT_TRIANGLE_H
#define ENGINE_MT_TRIANGLE_H

#include "engine/MtPlane.h"
#include "engine/MtVector.h"

struct MtSphere;

// Three corners. The name follows the executable's type name, triangle; the members' names are the property
// labels.
struct MtTriangle {
    MtVector3 p0, p1, p2;

    MtTriangle() {
    }
    MtTriangle(const MtVector3& a, const MtVector3& b, const MtVector3& c) : p0(a), p1(b), p2(c) {
    }
    MtTriangle& operator=(const MtTriangle& t) {
        p0 = t.p0;
        p1 = t.p1;
        p2 = t.p2;
        return *this;
    }

    // Probably a sphere around the triangle.
    void FUN_006b5a1c(MtSphere* sphere) const;

    // The names of these three are ours. The triangle's plane:
    MtPlane getPlane() const {
        MtVector3 e1 = p1 - p0;
        MtVector3 e2 = p2 - p0;
        MtVector3 n = MtNormalize(MtCross(e1, e2));
        MtPlane plane;
        plane.normal.x = n.x;
        plane.normal.y = n.y;
        plane.normal.z = n.z;
        plane.dist = -MtDot(p0, n);
        return plane;
    }
    // Whether the point is inside the triangle as seen from above.
    bool isUnder(const MtVector3& p) const {
        f32 side0 = sideOf(p0, p1, p);
        f32 side1 = sideOf(p1, p2, p);
        f32 side2 = sideOf(p2, p0, p);
        return side0 >= 0.0f && side1 >= 0.0f && side2 >= 0.0f;
    }
    // The signed area of (a, b, p) as seen from above, doubled.
    static f32 sideOf(const MtVector3& a, const MtVector3& b, const MtVector3& p) {
        return (p.x - a.x) * (b.z - a.z) - (b.x - a.x) * (p.z - a.z);
    }
    // Probably whether the position lies on the triangle, within the tolerance; what the flag asks for is not known.
    static bool FUN_001bfdc0(const MtTriangle& triangle, const MtVector3& pos, f32 tolerance, bool unk);
};

#endif
