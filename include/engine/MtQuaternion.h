#ifndef ENGINE_MT_QUATERNION_H
#define ENGINE_MT_QUATERNION_H

#include "types.h"

#include <float.h>
#include <math.h>

struct __attribute__((aligned(8))) MtQuaternion {
    f32 x, y, z, w;

    MtQuaternion() {
    }
    MtQuaternion& operator=(const MtQuaternion& q) {
        x = q.x;
        y = q.y;
        z = q.z;
        w = q.w;
        return *this;
    }
    MtQuaternion operator-() const {
        MtQuaternion out;
        out.x = -x;
        out.y = -y;
        out.z = -z;
        out.w = -w;
        return out;
    }
    MtQuaternion operator*(f32 s) const {
        MtQuaternion out;
        out.x = x * s;
        out.y = y * s;
        out.z = z * s;
        out.w = w * s;
        return out;
    }
    MtQuaternion operator+(const MtQuaternion& q) const {
        MtQuaternion out;
        out.x = x + q.x;
        out.y = y + q.y;
        out.z = z + q.z;
        out.w = w + q.w;
        return out;
    }
};

extern const MtQuaternion DAT_008edca0; // Probably the identity

// The rotation a part t of the way from a to b, the shorter way round. The name is ours.
inline MtQuaternion slerp(const MtQuaternion& a, const MtQuaternion& b, f32 t) {
    f32 dot = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    f32 sign = 1.0f;
    if (dot < 0.0f) {
        dot = -dot;
        sign = -1.0f;
    }
    f32 from, to;
    if (dot >= 1.0f - FLT_EPSILON) {
        from = 1.0f - t;
        to = t;
    } else {
        f32 angle = acosf(dot);
        f32 scale = 1.0f / sinf(angle);
        from = sinf((1.0f - t) * angle) * scale;
        to = sinf(t * angle) * scale;
    }
    return a * (sign * from) + b * to;
}

#endif
