#ifndef ENGINE_MT_VECTOR_H
#define ENGINE_MT_VECTOR_H

#include "types.h"

#include <float.h>
#include <math.h>

// Vectors as the engine copies them: component by component, the three-component one with its padding zeroed.
struct MtFloat3 {
    f32 x, y, z;

    MtFloat3() {
    }
    MtFloat3(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {
    }
};

// A least value and how far above it to go.
struct MtRange {
    f32 low, width;

    MtRange() {
    }
    MtRange(f32 low, f32 width) : low(low), width(width) {
    }
    MtRange(const MtRange& r) : low(r.low), width(r.width) {
    }
    f32 middle() const {
        return low + width * 0.5f;
    }
    f32 halfWidth() const {
        return width * 0.5f;
    }
};

// The length of the vector (x, y, z).
inline f32 MtLength(f32 x, f32 y, f32 z) {
    return sqrtf(x * x + y * y + z * z);
}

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
    MtVector3& operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    // The vector at length 1, or itself when it has none.
    MtVector3 getNormalized() const {
        f32 length = MtLength(x, y, z);
        if (length < FLT_EPSILON) {
            return *this;
        }
        MtVector3 result(*this);
        result *= 1.0f / length;
        return result;
    }
    bool operator!=(const MtVector3& v) const {
        return x != v.x || y != v.y || z != v.z;
    }
};

// An axis-aligned box.
struct MtAABB {
    MtVector3 min;
    MtVector3 max;
};

struct __attribute__((aligned(8))) MtVector4 {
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
    bool operator!=(const MtVector4& v) const {
        return x != v.x || y != v.y || z != v.z || w != v.w;
    }
};

extern const MtVector3 DAT_008edab0; // zero
extern const MtVector3 DAT_008edaf0; // Probably the up axis
extern const MtVector3 DAT_008edb00;

#endif
