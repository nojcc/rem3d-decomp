#ifndef ENGINE_MT_RAY_H
#define ENGINE_MT_RAY_H

#include "engine/MtPlane.h"
#include "engine/MtVector.h"

// A ray. The name follows the executable's type name, ray; the members' names are the property labels.
struct MtRay {
    MtVector3 from;
    MtVector3 dir;

    // Whether the ray meets the plane; t gets how far along dir, or FLT_MAX for a ray along the plane.
    static bool FUN_001c3ac4(const MtRay& ray, const MtPlane& plane);
    static bool FUN_001c3ad4(const MtRay& ray, const MtPlane& plane, f32* t);
};

#endif
