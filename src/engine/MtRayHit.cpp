#include "engine/MtRayY.h"

void MtRayHit::FUN_00694e00(const MtVector3& position, const MtVector3& direction, bool flag, f32 a, f32 b) {
    pos = position;
    normal = direction;
    unk20 = a;
    unk24 = b;
    unk28 = flag;
}
