#ifndef GAME_C_MERCE_STATE_H
#define GAME_C_MERCE_STATE_H

#include "game/cCharaStateBase.h"

namespace mercs {

class cMerceState : public cCharaStateBase {
    MT_CLASS(cMerceState)

    cMerceState(u8 unk0C) : cCharaStateBase(unk0C, 0) {
    }
    virtual ~cMerceState();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(uCharaBase* chara);
};

} // namespace mercs

#endif
