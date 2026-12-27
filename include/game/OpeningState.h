#ifndef GAME_OPENING_STATE_H
#define GAME_OPENING_STATE_H

#include "game/cCharaStateBase.h"

namespace mercs {

class Unk005bd1e8 {
  public:
    void FUN_005bd1e8(u32 arg);
    void FUN_005be9a4(s32 arg1, s32 arg2);

    char unk00[0xd4];
    u32 unkD4;
    char unkD8[0x70];
    u32 unk148;
};

class StateBase : public cCharaStateBase {
    MT_CLASS(StateBase)

    virtual ~StateBase();
};

class OpeningState : public StateBase {
    MT_CLASS(OpeningState)

    virtual ~OpeningState();
    virtual void vf30(uCharaBase* chara);

    u32 unk10;
    u32 unk14;
    Unk005bd1e8* unk18;
};

} // namespace mercs

#endif
