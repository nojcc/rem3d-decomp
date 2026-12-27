#ifndef ENGINE_MT_RAY_Y_H
#define ENGINE_MT_RAY_Y_H

#include "engine/MtPlane.h"
#include "engine/MtTriangle.h"
#include "engine/MtVector.h"

#include <float.h>
#include "engine/MtIntersect.h"

struct MtSphere;

// What a ray meets. The names of the type and of its members are ours, and their meanings are guesses.
struct MtRayHit {
    MtVector3 pos;
    MtVector3 normal;
    f32 unk20;
    f32 unk24;
    bool unk28;

    MtRayHit() : unk20(FLT_MAX), unk24(0.0f), unk28(false) {
    }
    void FUN_00694e00(const MtVector3& pos, const MtVector3& normal, bool flag, f32 a, f32 b);
};

// Probably a ray along the y axis. The members' names are the property labels.
struct MtRayY {
    MtFloat3 from;
    f32 dir;

    MtRayY& operator=(const MtRayY& r) {
        from = r.from;
        dir = r.dir;
        return *this;
    }

    // Whether the ray meets the triangle, and the plane.
    static bool FUN_001c490c(const MtRayY& ray, const MtTriangle& triangle);
    static bool FUN_001c4acc(const MtRayY& ray, const MtPlane& plane);
};

#endif
