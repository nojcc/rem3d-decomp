#ifndef GAME_UNK005E41F4_H
#define GAME_UNK005E41F4_H

#include "engine/MtVector.h"

namespace mercs {

class Unk005e41f4 {
  public:
    void FUN_005e3fe8(const MtVector3& pos, bool flag, f32 value1, f32 value2);
    void FUN_005e41f4(bool on);
    void FUN_005e3ecc();
    MtFloat3 getUnk220() const {
        return unk220;
    }

    char unk00[0x220];
    MtFloat3 unk220;
    u32 unk22C;
    MtVector3 unk230;
    char unk240[0x10];
};

} // namespace mercs

#endif
