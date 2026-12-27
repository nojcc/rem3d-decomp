#ifndef GAME_C_PULLEY_STATE_H
#define GAME_C_PULLEY_STATE_H

#include "game/EventStateBase.h"
#include "game/OM_NetParam.h"
#include "game/StateBase.h"
#include "game/cPosInterpolate.h"

namespace mercs {

// The states of one source file: waiting, being moved by a pulley and working it. The file's name is ours; the link
// order of its initialiser allows a stem of this length between those of cNeckControl and rAttackParam.

class WaitState : public StateBase {
    MT_CLASS(WaitState)

    virtual ~WaitState();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class MoveState : public StateBase {
    MT_CLASS(MoveState)

    virtual ~MoveState();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    cPosInterpolate unk10;
    bool unk50; // probably whether vf2C has made its first request
    s32 unk54;  // probably the number of the player who is moved
};

class PlayerPulleyMove : public EventStateBase {
    MT_CLASS(PlayerPulleyMove)

    PlayerPulleyMove() : EventStateBase(10) {
    }
    virtual ~PlayerPulleyMove();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf28(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class PulleyMove_NetParam : public OM_NetParam {
    MT_CLASS(PulleyMove_NetParam)

    PulleyMove_NetParam(s8 player = -1) : unk04(player) {
    }
    virtual ~PulleyMove_NetParam();
    virtual void vf10(MtPropertyList* list);

    s8 unk04; // probably the number of a player
};

} // namespace mercs

#endif
