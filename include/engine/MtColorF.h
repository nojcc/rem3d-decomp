#ifndef ENGINE_MT_COLOR_F_H
#define ENGINE_MT_COLOR_F_H

#include "engine/MtColor.h"

// A colour of four floats from 0 to 1. The name is ours.
struct __attribute__((aligned(8))) MtColorF {
    f32 r, g, b, a;

    MtColorF() {
    }
    MtColorF(f32 r, f32 g, f32 b, f32 a) : r(r), g(g), b(b), a(a) {
    }

    MtColor FUN_0071b398() const; // as four bytes, each at most 255
};

#endif
