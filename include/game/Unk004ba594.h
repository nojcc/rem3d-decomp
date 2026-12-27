#ifndef GAME_UNK004BA594_H
#define GAME_UNK004BA594_H

#include "types.h"

namespace mercs {

class Unk008be800 {
  public:
    u8 FUN_004d31f4(s32 index);
    u8 FUN_004d324c(s32 index);
    u8 FUN_004d3260(s32 index);
};

extern Unk008be800* DAT_008be800;

// Keeps a copy of some of the current settings.
class Unk004ba594 {
  public:
    void FUN_004ba594();

    char unk00[4];
    u8 unk04;
    u8 unk05;
    u8 unk06;
    u8 unk07;
    u8 unk08;
    u8 unk09;
    u32 unk0C;
    u32 unk10;
};

} // namespace mercs

#endif
