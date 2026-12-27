#ifndef ENGINE_MT_PLANE_H
#define ENGINE_MT_PLANE_H

#include "engine/MtVector.h"

// The names follow the executable's type names, plane and plane_xz; the members' names are ours.
struct MtPlane {
    MtFloat3 normal; // probably
    f32 dist;        // probably the distance from the origin

    MtPlane& operator=(const MtPlane& p) {
        normal = p.normal;
        dist = p.dist;
        return *this;
    }
};

struct MtPlaneXZ {
    f32 dist; // probably the height
};

#endif
