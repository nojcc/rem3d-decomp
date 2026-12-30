#ifndef GAME_PLAYER_ACTION_STATE_H
#define GAME_PLAYER_ACTION_STATE_H

#include "game/LowerStateBase.h"
#include "engine/MtPropertyList.h"
#include "engine/MtVector.h"

// The states of a player's actions, which one file registers. The file's name is a guess.
namespace mercs {

class MoveActionParam : public MtObject {
    MT_CLASS(MoveActionParam)

    virtual void vf10(MtPropertyList* list);

    MtVector3 mPosition;
    f32 mDirection;
    f32 mExParam;
};

class ClimbWallLow : public LowerStateBase {
    MT_CLASS(ClimbWallLow)

    ClimbWallLow() : LowerStateBase(4, 0) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class ClimbWallHigh : public LowerStateBase {
    MT_CLASS(ClimbWallHigh)

    ClimbWallHigh() : LowerStateBase(4, 0) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class ClimbOver : public LowerStateBase {
    MT_CLASS(ClimbOver)

    ClimbOver() : LowerStateBase(4, 0) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class FlyOut : public LowerStateBase {
    MT_CLASS(FlyOut)

    FlyOut() : LowerStateBase(4, 0) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class JumpDownState : public LowerStateBase {
    MT_CLASS(JumpDownState)

    JumpDownState() : LowerStateBase(4, 0) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    char unk14[8];
};

class JumpDownLowState : public LowerStateBase {
    MT_CLASS(JumpDownLowState)

    JumpDownLowState() : LowerStateBase(4, 0) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class JumpAcrossState : public LowerStateBase {
    MT_CLASS(JumpAcrossState)

    JumpAcrossState() : LowerStateBase(4, 0), unk24(0.0f) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    char unk14[0x10];
    f32 unk24;
};

class ClimbLadderState : public LowerStateBase {
    MT_CLASS(ClimbLadderState)

    ClimbLadderState() : LowerStateBase(4, 0) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    u32 unk14;
};

class ActionCommandParam : public MtObject {
    MT_CLASS(ActionCommandParam)

    ActionCommandParam() : mTargetSerialID(-1) {
    }
    virtual void vf10(MtPropertyList* list);

    u32 mTargetSerialID;
};

class BlowActionCommandState : public LowerStateBase {
    MT_CLASS(BlowActionCommandState)

    BlowActionCommandState() : LowerStateBase(5, 0) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    char unk14[0xc];
};

class GrappleActionCommandState : public LowerStateBase {
    MT_CLASS(GrappleActionCommandState)

    GrappleActionCommandState() : LowerStateBase(7, 0) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    s32 unk14; // probably which time to take
    char unk18[8];
    f32 unk20;
    f32 unk24;
};

f32 FUN_0056a0f0(u32 id, s32 no); // probably a time of a character's class

} // namespace mercs

#endif
