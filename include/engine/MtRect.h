#ifndef ENGINE_MT_RECT_H
#define ENGINE_MT_RECT_H

#include "types.h"

// The names follow the executable's names for the property types 0x10 to 0x12: point, size and rect. The members' names
// are ours.

// Probably aligned to 8, as a point or a size: the classes holding them have such an alignment.
struct __attribute__((aligned(8))) MtPoint {
    s32 x, y;
};

struct __attribute__((aligned(8))) MtSize {
    s32 w, h;

    MtSize() {
    }
    MtSize(s32 w, s32 h) : w(w), h(h) {
    }
};

extern const MtPoint DAT_008bfd00; // zero

struct MtRect {
    s32 l, t, r, b;

    MtRect() : l(0), t(0), r(0), b(0) {
    }
    MtRect(s32 l, s32 t, s32 r, s32 b) : l(l), t(t), r(r), b(b) {
    }
};

#endif
