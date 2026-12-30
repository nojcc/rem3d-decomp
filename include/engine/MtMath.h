#ifndef ENGINE_MT_MATH_H
#define ENGINE_MT_MATH_H

#include "types.h"

// The image holds two values of pi one unit apart, and conversions made from each. The names are ours.
static const f32 MT_PI = 3.14159265f;
static const f32 MT_PI_3141593 = 3.141593f;
static const f32 MT_DEG_TO_RAD = MT_PI_3141593 / 180.0f;
static const f32 MT_RAD_TO_DEG = 180.0f / MT_PI;

extern const f32 DAT_008e5990[]; // the sine of a full turn in 4096 steps

// The lesser and the greater of two values. The names are ours.
template <class T> inline T MtMin(T a, T b) {
    return a < b ? a : b;
}

template <class T> inline T MtMax(T a, T b) {
    return a > b ? a : b;
}

// The absolute value, made by clearing the sign. The name is ours.
inline f32 MtAbs(f32 x) {
    union {
        f32 f;
        u32 u;
    } value;
    value.f = x;
    value.u &= 0x7fffffff;
    return value.f;
}

// Whether a is less than b. The name is ours.
template <class T> inline bool MtIsLess(const T& a, const T& b) {
    return a < b;
}

// value held between low and high. The name is ours.
template <class T> inline const T& MtClamp(const T& value, const T& low, const T& high) {
    return value < low ? low : (value > high ? high : value);
}

// v held between 0 and 1, one bound after the other. The name is ours.
inline f32 MtSaturate(f32 v) {
    if (v < 0.0f) {
        v = 0.0f;
    }
    if (v > 1.0f) {
        v = 1.0f;
    }
    return v;
}

// The number of the step of DAT_008e5990 that an angle in radians falls in, in the low 12 bits: adding 1.5 * 2^23
// leaves the whole part in a float's low bits. The names of these three are ours.
inline u32 MtAngleStep(f32 radians) {
    union {
        f32 f;
        u32 u;
    } value;
    value.f = 12582912.0f + radians * (4096.0f / (2.0f * MT_PI));
    return value.u;
}

inline f32 MtTableSin(f32 radians) {
    return DAT_008e5990[MtAngleStep(radians) & 0xfff];
}

inline f32 MtTableCos(f32 radians) {
    return DAT_008e5990[(MtAngleStep(radians) + 1024) & 0xfff];
}

// What is left of x after as many whole y as fit, toward zero. The name is ours.
inline f32 MtFmod(f32 x, f32 y) {
    return x - static_cast<s32>(x / y) * y;
}

#endif
