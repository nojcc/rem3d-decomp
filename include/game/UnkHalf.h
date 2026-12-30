#ifndef GAME_UNK_HALF_H
#define GAME_UNK_HALF_H

#include "engine/MtVector.h"

namespace mercs {

// A 16-bit float with the sign in its lowest bit, then five bits of exponent and ten of fraction. The names are ours.
struct UnkHalf {
    u16 sign : 1;
    u16 exponent : 5;
    u16 fraction : 10;

    f32 toFloat() const {
        u32 bits;
        if (exponent == 0) {
            bits = (sign << 31) + (fraction << 13);
        } else if (exponent == 31) {
            bits = (sign << 31) + (fraction << 13) + 0x7f800000;
        } else {
            bits = (exponent << 23) + (sign << 31) + (fraction << 13) + 0x38000000;
        }
        f32 value = *reinterpret_cast<f32*>(&bits);
        return value;
    }

    UnkHalf& operator=(const UnkHalf& other) {
        sign = other.sign;
        exponent = other.exponent;
        fraction = other.fraction;
        return *this;
    }

    // What is too small to hold becomes zero.
    UnkHalf& set(f32 value) {
        union {
            f32 value;
            u32 bits;
        } u;
        u.value = value;
        u32 negative = u.bits >> 31;
        s32 power = (u.bits << 1) >> 24;
        s32 fractionBits = u.bits & 0x7fffff;
        sign = negative;
        fraction = fractionBits >> 13;
        if (power == 0) {
            exponent = 0;
        } else if (power == 255) {
            exponent = 31;
        } else {
            power -= 112;
            if (power <= 0) {
                sign = 0;
                fraction = 0;
                exponent = 0;
            } else {
                exponent = power;
            }
        }
        return *this;
    }
};

// Three of them. Each class that sends a position packs it in a type of its own, which derives from this.
struct UnkHalfVector3 {
    UnkHalf x, y, z;

    // the three as a vector
    MtVector3 toVector() const {
        MtVector3 v;
        v.x = x.toFloat();
        v.y = y.toFloat();
        v.z = z.toFloat();
        return v;
    }
    // makes the three those of a vector
    void set(const MtVector3& v) {
        UnkHalf half;
        x = half.set(v.x);
        y = half.set(v.y);
        z = half.set(v.z);
    }
};

} // namespace mercs

#endif
