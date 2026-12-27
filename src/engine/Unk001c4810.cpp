#include "engine/Unk001c4810.h"
#include <float.h>
#include <math.h>

// The name is ours: the dot product of the vectors' first three components.
static inline f32 dot(const MtVector3& v, const MtVector4& plane) {
    return v.x * plane.x + v.y * plane.y + v.z * plane.z;
}

bool FUN_001c4810(const Unk001c4810& line, const MtVector4& plane, f32* t) {
    f32 along = dot(line.unk10, plane);
    f32 distance = dot(line.unk00, plane) + plane.w;
    if (along > -1.0e-5f && along < 1.0e-5f) {
        *t = FLT_MAX;
        return fabsf(distance) <= FLT_EPSILON;
    }
    *t = -distance / along;
    return true;
}
