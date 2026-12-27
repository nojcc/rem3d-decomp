#ifndef GAME_UNK00707650_H
#define GAME_UNK00707650_H

#include "engine/MtVector.h"

namespace mercs {

// The two functions are const members of classes whose names are unknown. By their place in
// the image the names have 28 characters, and the classes are named after the functions here.

// A packed position.
struct Unk00707650Vector {
    MtVector3 FUN_00707650() const;

    u16 unk00[3];
};

// A position and a direction, packed.
struct Unk00707650 {
    f32 FUN_00707778() const;

    u32 unk00;
    Unk00707650Vector unk04;
    u16 unk0A;
};

} // namespace mercs

#endif
