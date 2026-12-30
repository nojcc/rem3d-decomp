#ifndef ENGINE_MT_FLOAT4_H
#define ENGINE_MT_FLOAT4_H

#include "types.h"

// Four floats, after the name of the property type.
struct MtFloat4 {
    f32 x, y, z, w;

    MtFloat4() {
    }
    MtFloat4(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {
    }
};

#endif
