#ifndef GAME_UNK008D5838_H
#define GAME_UNK008D5838_H

#include "engine/MtSingleton.h"
#include "types.h"

namespace mercs {

// The single instance whose pointer is at 0x8D5838.
class Unk008d5838 {
    MT_SINGLETON(Unk008d5838)

  public:
    char unk00[0x20];
    u8 unk20;
    char unk21[3];
    u8 unk24;
    u8 unk25;
    char unk26[2];
    u32 unk28;
    u32 unk2C;
};

} // namespace mercs

#endif
