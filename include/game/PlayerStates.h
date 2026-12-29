#ifndef GAME_PLAYER_STATES_H
#define GAME_PLAYER_STATES_H

#include "engine/MtVector.h"
#include "game/EventStateBase.h"
#include "game/OM_NetParam.h"
#include "game/StateBase.h"
#include "game/cMajiniStateBase.h"
#include "game/cPosInterpolate.h"

namespace mercs {

// The states of one source file: standing, falling, being down and the ladders. The file's name is ours; the link
// order of its initialiser allows a stem of this length that starts with a capital.

class uLadder;

class DownState : public StateBase {
    MT_CLASS(DownState)

    virtual ~DownState();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf20(uCharaBase* chara);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class StandingState : public StateBase {
    MT_CLASS(StandingState)

    virtual ~StandingState();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf20(uCharaBase* chara);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    cPosInterpolate unk10;
    bool unk50;
    s8 unk51;
    s8 unk52;
    char unk53[5];
};

class StandState : public StateBase {
    MT_CLASS(StandState)

    virtual ~StandState();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf20(uCharaBase* chara);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    void FUN_0059c674(uLadder* ladder);
    void FUN_0059c898(uLadder* ladder);

    cPosInterpolate unk10;
    bool unk50;
    char unk51[7];
};

class FallState : public StateBase {
    MT_CLASS(FallState)

    virtual ~FallState();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf20(uCharaBase* chara);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    s32 unk10; // the step
    u32 unk14;
};

class PlayerStandLadder : public EventStateBase {
    MT_CLASS(PlayerStandLadder)

    PlayerStandLadder() : EventStateBase(10) {
    }
    virtual ~PlayerStandLadder();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf28(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class PlayerFallLadder : public EventStateBase {
    MT_CLASS(PlayerFallLadder)

    PlayerFallLadder() : EventStateBase(10) {
    }
    virtual ~PlayerFallLadder();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf28(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class PlayerClimbLadder : public EventStateBase {
    MT_CLASS(PlayerClimbLadder)

    PlayerClimbLadder() : EventStateBase(10) {
    }
    virtual ~PlayerClimbLadder();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf28(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    bool FUN_0059d894(uCharaBase* chara, MtVector3* pos);

    u32 unk1C;
    u32 unk20;
    char unk24[4];
    MtVector3 unk28;
};

class cMajiniStateLadderClimb : public cMajiniStateBase {
    MT_CLASS(cMajiniStateLadderClimb)

    cMajiniStateLadderClimb() : cMajiniStateBase(4, 0) {
    }
    virtual ~cMajiniStateLadderClimb();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    MtVector3 unk10; // the scale to give back
    char unk20[4];
    u32 unk24;
    u32 unk28;
    char unk2C[4];
    MtVector3 unk30;
};

class cMajiniStateLadderStand : public cMajiniStateBase {
    MT_CLASS(cMajiniStateLadderStand)

    cMajiniStateLadderStand() : cMajiniStateBase(4, 0) {
    }
    virtual ~cMajiniStateLadderStand();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    MtVector3 unk10; // the scale to give back
    char unk20[8];
};

// What the ladder states send with their request.
class LadderMove_NetParam : public OM_NetParam {
    MT_CLASS(LadderMove_NetParam)

    LadderMove_NetParam(s8 player = -1, s8 enemy = -1) : mMovePlayer(player), mMoveEnemy(enemy) {
    }
    virtual ~LadderMove_NetParam();
    virtual void vf10(MtPropertyList* list);

    s8 mMovePlayer;
    s8 mMoveEnemy;
};

} // namespace mercs

#endif
