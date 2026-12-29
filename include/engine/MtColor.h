#ifndef ENGINE_MT_COLOR_H
#define ENGINE_MT_COLOR_H

#include "types.h"

// A colour of four bytes, copied as one word. The name is ours, after the property type.
struct MtColor {
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        } c;
    };

    MtColor() {
    }
    MtColor(u8 r, u8 g, u8 b, u8 a) {
        c.r = r;
        c.g = g;
        c.b = b;
        c.a = a;
    }
    explicit MtColor(u32 rgba) : rgba(rgba) {
    }
    MtColor(const MtColor& other) : rgba(other.rgba) {
    }
    MtColor& operator=(const MtColor& other) {
        rgba = other.rgba;
        return *this;
    }
};

extern const MtColor DAT_008b6490; // probably white
extern const MtColor DAT_008b6494; // probably opaque black

#endif
