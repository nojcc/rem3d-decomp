#ifndef GAME_GET_DISTANCE_H
#define GAME_GET_DISTANCE_H

#include "engine/MtVector.h"

namespace mercs {

// How far apart two places are. The name is ours.
inline f32 getDistance(MtVector3 from, const MtVector3& to) {
    from -= to;
    return from.length();
}

} // namespace mercs

#endif
