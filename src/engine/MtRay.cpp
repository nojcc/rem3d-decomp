#include "engine/MtRay.h"

// The original calls the test below; in one file with it, ours takes it in.
#ifdef NON_MATCHING
bool MtRay::FUN_001c3ac4(const MtRay& ray, const MtPlane& plane) {
    f32 t;
    return FUN_001c3ad4(ray, plane, &t);
}
#endif

// The original loads FLT_EPSILON into a register and makes its negative there, where ours compares with constants.
#ifdef NON_MATCHING
bool MtRay::FUN_001c3ad4(const MtRay& ray, const MtPlane& plane, f32* t) {
    f32 rate = ray.dir.x * plane.normal.x + ray.dir.y * plane.normal.y + ray.dir.z * plane.normal.z;
    if (rate < FLT_EPSILON && rate > -FLT_EPSILON) {
        *t = FLT_MAX;
        return false;
    }
    *t = -(ray.from.x * plane.normal.x + ray.from.y * plane.normal.y + ray.from.z * plane.normal.z + plane.dist) / rate;
    return *t >= 0.0f;
}
#endif
