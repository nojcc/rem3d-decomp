#include "engine/uImagePlaneFilter.h"

// The name is ours: a colour component as a byte.
static inline u32 toByte(f32 value) {
    return value >= 1.0f ? 255 : static_cast<u32>(value * 255.0f);
}

void uImagePlaneFilter::FUN_0026d858(const MtVector4& color) {
    unkA0[0] = toByte(color.x);
    unkA0[1] = toByte(color.y);
    unkA0[2] = toByte(color.z);
    unkA0[3] = toByte(color.w);
}
