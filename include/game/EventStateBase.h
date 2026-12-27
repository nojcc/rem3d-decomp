#ifndef GAME_EVENT_STATE_BASE_H
#define GAME_EVENT_STATE_BASE_H

#include "game/cCharaStateBase.h"

namespace mercs {

// The base of the states that act on something in the stage.
class EventStateBase : public cCharaStateBase {
    MT_CLASS(EventStateBase)

    EventStateBase(u32 unk08) : cCharaStateBase(13, unk08) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf20(uCharaBase* chara);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    u32 unk10;
    s32 unk14;
    u32 unk18;
};

} // namespace mercs

#endif
