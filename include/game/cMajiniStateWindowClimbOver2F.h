#ifndef GAME_C_MAJINI_STATE_WINDOW_CLIMB_OVER2_F_H
#define GAME_C_MAJINI_STATE_WINDOW_CLIMB_OVER2_F_H

#include "game/cMajiniStateBase.h"

namespace mercs {

class cMajiniStateWindowClimbOver2F : public cMajiniStateBase {
    MT_CLASS(cMajiniStateWindowClimbOver2F)

    cMajiniStateWindowClimbOver2F() : cMajiniStateBase(4, 0), unk1C(0.0f) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);

    u32 unk10;
    u32 unk14;
    u32 unk18;
    f32 unk1C;
    u32 unk20;
    u32 unk24;
};

} // namespace mercs

#endif
