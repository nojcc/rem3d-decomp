#ifndef GAME_GET_POSITION_H
#define GAME_GET_POSITION_H

#include "engine/uCoord.h"

namespace mercs {

// Where the last row of its matrix puts a unit. The name is ours.
inline MtVector3 getPosition(const uCoord* coord) {
    return MtVector3(coord->unkB0.v[3].x, coord->unkB0.v[3].y, coord->unkB0.v[3].z);
}

// The same place copied out of the row one component at a time, as some functions have it. The name is ours.
inline MtVector3 copyPosition(const uCoord* coord) {
    return MtVector3(coord->unkB0.v[3]);
}

} // namespace mercs

#endif
