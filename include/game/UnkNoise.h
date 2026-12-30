#ifndef GAME_UNK_NOISE_H
#define GAME_UNK_NOISE_H

#include "engine/MtVector.h"

namespace mercs {

// A place an enemy knows of and how much it counts there. The name is ours.
struct UnkNoise {
    s32 unk00;
    MtVector3 unk08;
};

} // namespace mercs

#endif
