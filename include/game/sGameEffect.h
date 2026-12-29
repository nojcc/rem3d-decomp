#ifndef GAME_S_GAME_EFFECT_H
#define GAME_S_GAME_EFFECT_H

#include "engine/MtSingleton.h"
#include "types.h"

namespace mercs {

class sGameEffect : public MtSingleton<sGameEffect> {
    MT_CLASS(sGameEffect)

    char unk18[0xf0];
    s32 unk108; // probably the stage's number
    char unk10C[0x14];
};

} // namespace mercs

#endif
