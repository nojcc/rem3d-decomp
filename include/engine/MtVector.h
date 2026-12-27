#ifndef ENGINE_MT_VECTOR_H
#define ENGINE_MT_VECTOR_H

#include "types.h"

// Vectors as the engine copies them: component by component, the three-component one with its padding zeroed.
struct MtFloat3 {
    f32 x, y, z;

    MtFloat3() {
    }
    MtFloat3(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {
    }
};

struct __attribute__((aligned(8))) MtVector3 {
    f32 x, y, z, pad;

    MtVector3() : pad(0.0f) {
    }
    MtVector3(f32 x, f32 y, f32 z) : x(x), y(y), z(z), pad(0.0f) {
    }
    MtVector3(const MtVector3& v) : x(v.x), y(v.y), z(v.z), pad(0.0f) {
    }
    MtVector3& operator=(const MtVector3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        pad = 0.0f;
        return *this;
    }
    MtVector3& operator=(const MtFloat3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        pad = 0.0f;
        return *this;
    }
};

// An axis-aligned box.
struct MtAABB {
    MtVector3 min;
    MtVector3 max;
};

struct MtVector4 {
    f32 x, y, z, w;

    MtVector4() {
    }
    MtVector4(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {
    }
    MtVector4(const MtVector4& v) : x(v.x), y(v.y), z(v.z), w(v.w) {
    }
    MtVector4& operator=(const MtVector4& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }
};

extern const MtVector3 DAT_008edab0; // zero
extern const MtVector3 DAT_008edb00;

#endif
