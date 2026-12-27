#ifndef GAME_UNK008D5830_H
#define GAME_UNK008D5830_H

#include "types.h"

namespace mercs {

class Unk008d5830 {
  public:
    void FUN_00497900(u32 arg);
};

extern Unk008d5830* DAT_008d5830;

struct Unk008b4780 {
    char unk00[0xc];
    f32 unk0C; // a distance
};

extern Unk008b4780 DAT_008b4780;

} // namespace mercs

#endif
