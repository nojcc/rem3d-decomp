#ifndef GAME_GET_DISTANCE_XZ_H
#define GAME_GET_DISTANCE_XZ_H

#include "engine/MtVector.h"

namespace mercs {

// How far apart two places are, leaving their heights out. The name is ours.
inline f32 getDistanceXZ(MtVector3 from, MtVector3 to) {
    from.y = 0.0f;
    to.y = 0.0f;
    return (from - to).length();
}

} // namespace mercs

#endif
