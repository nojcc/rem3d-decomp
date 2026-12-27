#ifndef GAME_UNK_005BD1E8_H
#define GAME_UNK_005BD1E8_H

#include "types.h"

namespace mercs {

// A class nobody can name.
class Unk005bd1e8 {
  public:
    void FUN_005bd1e8(u32 arg);
    void FUN_005be9a4(s32 arg1, s32 arg2);
    s32 FUN_005bdbb0(); // probably its state

    char unk00[0xd4];
    u32 unkD4;
    char unkD8[0x70];
    u32 unk148;
    char unk14C[8];
    u32 unk154;
};

} // namespace mercs

#endif
