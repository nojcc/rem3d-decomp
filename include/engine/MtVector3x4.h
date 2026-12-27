#ifndef ENGINE_MT_VECTOR_3X4_H
#define ENGINE_MT_VECTOR_3X4_H

#include "types.h"

// Four values side by side. The name is ours.
struct MtLane4 {
    f32 x, y, z, w;

    void operator=(const MtLane4& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
    }
};

// The three axes of four points. The name is ours.
struct MtVector3x4 {
    MtLane4 x;
    MtLane4 y;
    MtLane4 z;
};

#endif
