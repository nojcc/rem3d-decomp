#ifndef ENGINE_UNK00271648_H
#define ENGINE_UNK00271648_H

#include "types.h"

// A wave with a random height: each time the cycle wraps, the logistic map gives the next one.
class Unk00271648 {
  public:
    Unk00271648() : unk0(0.01f), unk4(3.96f), unk8(0.0f), unkC(0.01f) {
    }
    // Advances the cycle by dt and returns the wave's value there.
    f32 FUN_00271648(f32 dt);

    f32 unk0; // the map's value
    f32 unk4; // the map's rate
    f32 unk8; // the cycle, 0 to 1
    f32 unkC; // what a unit of time adds to the cycle
};

#endif
