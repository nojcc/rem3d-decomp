#ifndef ENGINE_UNK00329B1C_H
#define ENGINE_UNK00329B1C_H

#include "types.h"

// Where it lies, FUN_003296e8 cannot be a free function.
class Unk00915148 {
  public:
    static Unk00915148* FUN_003296e8();
};

// What FUN_00329884 reads. The names are ours.
struct Unk00329884 {
    u32 hold;
    u32 trigger;
    u32 release;
    s16 x;
    s16 y;
};

// Probably reads the buttons and the circle pad.
class Unk00329b1c {
  public:
    Unk00329b1c(Unk00915148* device);
    bool FUN_00329884(Unk00329884* status);
    void FUN_00329a4c(s32 min, s32 max); // probably sets the stick's clamp
    f32 FUN_00329a98(s32 value);         // probably scales a stick value to -1 to 1

    char unk00[0x19];
    u8 unk19; // probably the clamp's kind
    char unk1A[0x1e];
};

#endif
