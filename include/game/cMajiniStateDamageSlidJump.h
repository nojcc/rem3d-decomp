#ifndef GAME_C_MAJINI_STATE_DAMAGE_SLID_JUMP_H
#define GAME_C_MAJINI_STATE_DAMAGE_SLID_JUMP_H

#include "game/cMajiniStateBase.h"

namespace mercs {

class cMajiniStateDamageCommon : public cMajiniStateBase {
    MT_CLASS(cMajiniStateDamageCommon)

    u32 unk10;
    u32 unk14;
};

class cMajiniStateDamageSlidJump : public cMajiniStateDamageCommon {
    MT_CLASS(cMajiniStateDamageSlidJump)

    // What the state is entered with; the name is after the one function that reads it.
    struct Param {
        u32 unk00[2];
        u32 unk08;
    };

    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);

    f32 unk18; // the height the character started at
};

} // namespace mercs

#endif
