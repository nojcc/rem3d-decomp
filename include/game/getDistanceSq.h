#ifndef GAME_GET_DISTANCE_SQ_H
#define GAME_GET_DISTANCE_SQ_H

#include "engine/MtVector.h"

namespace mercs {

// The square of the distance between two points. The name is ours.
inline f32 getDistanceSq(const MtVector3& from, const MtVector3& to) {
    return (to - from).lengthSq();
}

} // namespace mercs

#endif
