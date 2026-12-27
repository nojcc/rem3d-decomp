#ifndef ENGINE_MT_FLOAT2_H
#define ENGINE_MT_FLOAT2_H

#include "types.h"

// Two floats, after the name of the property type.
struct __attribute__((aligned(8))) MtFloat2 {
    f32 x, y;

    MtFloat2() {
    }
    MtFloat2(f32 x, f32 y) : x(x), y(y) {
    }
};

#endif
