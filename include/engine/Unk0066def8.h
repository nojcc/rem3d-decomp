#ifndef ENGINE_UNK0066DEF8_H
#define ENGINE_UNK0066DEF8_H

#include "types.h"

// Four numbers that the constructor, at 0x66def8, leaves as they are.
struct __attribute__((aligned(8))) Unk0066def8 {
    f32 unk00[4];

    Unk0066def8();
};

#endif
