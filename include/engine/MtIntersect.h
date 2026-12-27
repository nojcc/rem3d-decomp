#ifndef ENGINE_MT_INTERSECT_H
#define ENGINE_MT_INTERSECT_H

#include "engine/MtVector.h"

struct MtAABB;
struct MtPlane;
struct MtRay;
struct MtRayHit;
struct MtRayY;
struct MtTriangle;

// The tests of one shape against another. No function without a class lies where these do in the link order, so a
// class holds them; its name is not known.
class Unk001a0bcc {
  public:
    // The triangle's tests against a box and another triangle.
    static bool FUN_001bf2ac(const MtTriangle& triangle, const MtAABB& box);
    static bool FUN_001c0048(const MtTriangle& triangle, const MtTriangle& other);
    // The test of a ray against a plane; hit may be null.
    static bool FUN_001a0bcc(const MtRayY& ray, const MtPlane& plane, bool flag, MtRayHit* hit, bool flag2);
    // The ray's tests against the box and the triangle.
    static bool FUN_001c4104(const MtAABB& box, const MtRay& ray);
    static bool FUN_001befac(const MtTriangle& triangle, const MtRay& ray);
};

#endif
