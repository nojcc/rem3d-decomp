#ifndef GAME_UNK005E41F4_H
#define GAME_UNK005E41F4_H

#include "engine/MtVector.h"

namespace mercs {

class Unk005e41f4 {
  public:
    void FUN_005e41f4(bool on);
    MtFloat3 getUnk220() const {
        return unk220;
    }

    char unk00[0x220];
    MtFloat3 unk220;
    u32 unk22C;
    MtVector3 unk230;
};

} // namespace mercs

#endif
