#ifndef ENGINE_MT_VECTOR_H
#define ENGINE_MT_VECTOR_H

#include "engine/MtMath.h"
#include "types.h"

#include <float.h>
#include <math.h>

struct MtVector3;
struct MtVector4;

// Vectors as the engine copies them: component by component, the three-component one with its padding zeroed.
struct MtFloat3 {
    f32 x, y, z;

    MtFloat3() {
    }
    MtFloat3(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {
    }
    MtFloat3(const MtVector3& v);
    MtFloat3& operator=(const MtVector3& v);
};

// Made from another one it is copied as a whole; an assignment goes component by component.
struct MtVector2 {
    f32 x, y;

    MtVector2() {
    }
    MtVector2(f32 x, f32 y) : x(x), y(y) {
    }
    MtVector2& operator=(const MtVector2& v) {
        x = v.x;
        y = v.y;
        return *this;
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
    // The value that far along the range, from 0 to 1. The name is ours.
    f32 at(f32 t) const {
        return low + width * t;
    }
    f32 middle() const {
        return low + width * 0.5f;
    }
    f32 halfWidth() const {
        return width * 0.5f;
    }
};

// Two ends as a least value and a range, whichever end is the smaller. The name is ours.
inline MtRange makeRange(f32 low, f32 high) {
    MtRange range;
    if (low < high) {
        range.low = low;
        range.width = high - low;
    } else {
        range.low = high;
        range.width = low - high;
    }
    return range;
}

// The length of the vector (x, y, z).
inline f32 MtLength(f32 x, f32 y, f32 z) {
    return sqrtf(x * x + y * y + z * z);
}

struct __attribute__((aligned(8))) MtVector3 {
    f32 x, y, z, pad;

    MtVector3() : pad(0.0f) {
    }
    explicit MtVector3(f32 v) {
        x = y = z = v;
        pad = 0.0f;
    }
    MtVector3(f32 x, f32 y, f32 z) : x(x), y(y), z(z), pad(0.0f) {
    }
    MtVector3(const MtVector3& v) : x(v.x), y(v.y), z(v.z), pad(0.0f) {
    }
    explicit MtVector3(const MtVector4& v); // its x, y and z
    MtVector3& operator=(const MtVector3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        pad = 0.0f;
        return *this;
    }
    MtVector3& operator=(const MtVector4& v); // its x, y and z
    MtVector3& operator=(const MtFloat3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        pad = 0.0f;
        return *this;
    }
    // The i-th of x, y, z and the padding.
    f32& operator[](u32 i) {
        return (&x)[i];
    }
    const f32& operator[](u32 i) const {
        return const_cast<MtVector3&>(*this)[i];
    }
    explicit MtVector3(const MtFloat3& v) : x(v.x), y(v.y), z(v.z), pad(0.0f) {
    }
    MtVector3 operator-() const {
        return MtVector3(-x, -y, -z);
    }
    MtVector3 operator-(const MtVector3& v) const {
        return MtVector3(x - v.x, y - v.y, z - v.z);
    }
    MtVector3 operator+(const MtVector3& v) const {
        return MtVector3(x + v.x, y + v.y, z + v.z);
    }
    MtVector3 operator*(f32 s) const {
        return MtVector3(x * s, y * s, z * s);
    }
    MtVector3& operator+=(const MtVector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    MtVector3& operator-=(const MtVector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    MtVector3& operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    f32 length() const {
        return MtLength(x, y, z);
    }
    // The name is ours: the squared length.
    f32 lengthSq() const {
        return x * x + y * y + z * z;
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

// The names of these three are ours.
inline f32 MtDot(const MtVector3& a, const MtVector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline MtVector3 MtCross(const MtVector3& a, const MtVector3& b) {
    return MtVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
// The same vector as getNormalized(), but built from its parts; the two do not compile alike.
inline MtVector3 MtNormalize(const MtVector3& v) {
    f32 length = v.length();
    if (length < FLT_EPSILON) {
        return v;
    }
    f32 s = 1.0f / length;
    return MtVector3(v.x * s, v.y * s, v.z * s);
}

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
    MtVector4(const MtVector3& v, f32 w) : x(v.x), y(v.y), z(v.z), w(w) {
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
    // The i-th of x, y, z and w.
    f32& operator[](u32 i) {
        return (&x)[i];
    }
    const f32& operator[](u32 i) const {
        return const_cast<MtVector4&>(*this)[i];
    }
    MtVector4& operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
        w *= s;
        return *this;
    }
    MtVector4 operator+(const MtVector4& v) const {
        return MtVector4(x + v.x, y + v.y, z + v.z, w + v.w);
    }
    MtVector4& operator+=(const MtVector4& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        w += v.w;
        return *this;
    }
    MtVector4& operator-=(const MtVector4& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        w -= v.w;
        return *this;
    }
    MtVector4 operator*(f32 s) const {
        return MtVector4(x * s, y * s, z * s, w * s);
    }
    bool operator!=(const MtVector4& v) const {
        return x != v.x || y != v.y || z != v.z || w != v.w;
    }
};

inline MtVector3::MtVector3(const MtVector4& v) : x(v.x), y(v.y), z(v.z), pad(0.0f) {
}

inline MtVector3& MtVector3::operator=(const MtVector4& v) {
    x = v.x;
    y = v.y;
    z = v.z;
    pad = 0.0f;
    return *this;
}

inline MtFloat3::MtFloat3(const MtVector3& v) {
    x = v.x;
    y = v.y;
    z = v.z;
}

inline MtFloat3& MtFloat3::operator=(const MtVector3& v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
}

extern const MtVector3 DAT_008edab0; // zero
extern const MtVector3 DAT_008edac0;
extern MtVector2 DAT_008be5b0;       // zero
extern MtVector2 DAT_008be5b8;       // zero
extern const MtVector4 DAT_008eda00; // zero
extern const MtVector4 DAT_008eda10;
extern const MtAABB DAT_00916648; // Probably the box that holds nothing
extern const MtAABB DAT_00916628;
extern const MtVector3 DAT_008edaf0; // Probably the up axis
extern const MtVector3 DAT_008edae0;
extern const MtVector3 DAT_008edb00;
// The limits a box that is being grown starts from: the lowest and the highest vector.
extern const MtVector3 DAT_008edb10;
extern const MtVector3 DAT_008edb20;

// The lesser and the greater of two vectors, component by component. The names are ours.
inline MtVector3 minOf(const MtVector3& a, const MtVector3& b) {
    return MtVector3(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z);
}

inline MtVector3 maxOf(const MtVector3& a, const MtVector3& b) {
    return MtVector3(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z);
}

// The squared length of a row, all four numbers of it. The name is ours.
inline f32 lengthSq(const MtVector4& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w;
}

#endif
