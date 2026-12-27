#include "engine/MtRayY.h"

// The plane and the tests are the original's; the registers and the order of the loads differ.
#ifdef NON_MATCHING
bool MtRayY::FUN_001c490c(const MtRayY& ray, const MtTriangle& triangle) {
    MtPlane plane = triangle.getPlane();
    MtRayHit hit;
    if (Unk001a0bcc::FUN_001a0bcc(ray, plane, false, &hit, false)) {
        if (triangle.isUnder(hit.pos)) {
            return true;
        }
    }
    return false;
}
#endif

bool MtRayY::FUN_001c4acc(const MtRayY& ray, const MtPlane& plane) {
    return Unk001a0bcc::FUN_001a0bcc(ray, plane, false, 0, false);
}
