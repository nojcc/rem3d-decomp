#ifndef ENGINE_MT_QUATERNION_H
#define ENGINE_MT_QUATERNION_H

#include "types.h"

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
};

extern const MtQuaternion DAT_008edca0; // Probably the identity

#endif
