#ifndef GAME_C_MERCE_STATE_H
#define GAME_C_MERCE_STATE_H

#include "game/cCharaStateBase.h"

namespace mercs {

class cMerceState : public cCharaStateBase {
    MT_CLASS(cMerceState)

    cMerceState(u8 unk0C) : cCharaStateBase(unk0C, 0) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf20(uCharaBase* chara);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

} // namespace mercs

#endif
