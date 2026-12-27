#ifndef GAME_LOWER_STATE_BASE_H
#define GAME_LOWER_STATE_BASE_H

#include "game/cCharaStateBase.h"

namespace mercs {

// The base of the states of a player's legs, and of others. Another file registers it.
class LowerStateBase : public cCharaStateBase {
    MT_CLASS(LowerStateBase)

    LowerStateBase(u8 unk0C, u32 unk08) : cCharaStateBase(unk0C, unk08) {
    }
    virtual ~LowerStateBase(); // does nothing
    virtual void vf1C(uCharaBase* chara);
    virtual void vf20(uCharaBase* chara);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);

    u32 unk10;
};

} // namespace mercs

#endif
