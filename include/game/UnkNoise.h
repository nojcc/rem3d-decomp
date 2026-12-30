#ifndef GAME_UNK_NOISE_H
#define GAME_UNK_NOISE_H

#include "engine/MtVector.h"

namespace mercs {

// A place an enemy knows of and how much it counts there. The name is ours.
struct UnkNoise {
    s32 unk00;
    MtVector3 unk08;
};

// An UnkNoise as it is shared with the other players. The name is ours.
struct UnkPackedNoise {
    char unk00[8];
};

void FUN_0054437c(UnkPackedNoise* out, const UnkNoise& noise); // packs it
UnkNoise FUN_007056e0(const UnkPackedNoise* packed);           // unpacks it

} // namespace mercs

#endif
