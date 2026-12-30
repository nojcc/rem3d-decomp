#ifndef GAME_S_GAME_EFFECT_H
#define GAME_S_GAME_EFFECT_H

#include "engine/MtSingleton.h"
#include "types.h"

namespace mercs {

class sGameEffect : public MtSingleton<sGameEffect> {
    MT_CLASS(sGameEffect)

    void FUN_005c29ac();

    char unk18[0xf0];
    // aS0000 to aS00c0 set it in vf34: 0 to 11 in the order of their names, but aS00c0 gives 11 like aS00b0.
    s32 unk108;
    char unk10C[0x14];
};

} // namespace mercs

#endif
