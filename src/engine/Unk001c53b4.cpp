#include "engine/Unk001c4810.h"

bool FUN_001c53b4(const MtVector4& a, const MtVector4& b) {
    f32 x = b.x - a.x;
    f32 y = b.y - a.y;
    f32 z = b.z - a.z;
    f32 radius = a.w + b.w;
    f32 distanceSq = x * x + y * y + z * z;
    f32 radiusSq = radius * radius;
    return distanceSq <= radiusSq;
}
