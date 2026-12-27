// The states of a player's actions. One original file: one static initialiser registers these classes. The
// file's name is a guess. The registrations are not here yet: the initialiser also sets the pointers of three
// systems to zero, and only functions that are not written use them.
#include "demo/PlayerActionState.h"

#include "demo/uCharaBase.h"

namespace app {

MT_NEW_INSTANCE(MoveActionParam)
MT_NEW_INSTANCE(ClimbWallLow)
MT_NEW_INSTANCE(ClimbWallHigh)
MT_NEW_INSTANCE(ClimbOver)
MT_NEW_INSTANCE(FlyOut)
MT_NEW_INSTANCE(JumpDownState)
MT_NEW_INSTANCE(JumpDownLowState)
MT_NEW_INSTANCE(JumpAcrossState)
MT_NEW_INSTANCE(ClimbLadderState)
MT_NEW_INSTANCE(EludeBeginState)
MT_NEW_INSTANCE(EludeState)
MT_NEW_INSTANCE(EludeState::Param)
MT_NEW_INSTANCE(ActionCommandParam)
MT_NEW_INSTANCE(BlowActionCommandState)
MT_NEW_INSTANCE(GrappleActionCommandState)
MT_NEW_INSTANCE(SetupMine)

LowerStateBase::~LowerStateBase() {
}

void LowerStateBase::vf20(uCharaBase* chara) {
}

void LowerStateBase::vf24(uCharaBase* chara) {
}

void EludeState::vf1C(uCharaBase* chara) {
    LowerStateBase::vf28(chara);
}

void EludeState::vf2C(uCharaBase* chara) {
    if (chara->getMotion(0)->FUN_00719ea0()) {
        FUN_003f39c4();
    }
}

void EludeBeginState::vf1C(uCharaBase* chara) {
    LowerStateBase::vf1C(chara);
}

void EludeBeginState::vf28(uCharaBase* chara) {
    LowerStateBase::vf28(chara);
}

void JumpDownState::vf1C(uCharaBase* chara) {
    LowerStateBase::vf1C(chara);
}

void JumpDownLowState::vf1C(uCharaBase* chara) {
    LowerStateBase::vf1C(chara);
}

void ClimbLadderState::vf1C(uCharaBase* chara) {
    LowerStateBase::vf1C(chara);
}

void GrappleActionCommandState::vf1C(uCharaBase* chara) {
    if (FUN_006e5428() == 2) {
        LowerStateBase::vf1C(chara);
    }
}

void ClimbWallLow::vf2C(uCharaBase* chara) {
    switch (FUN_006e5428()) {
        case 0:
            if (!chara->FUN_00415bb0()) {
                FUN_003f39a4(1);
            }
            break;
        case 1:
            if (chara->getMotion(0)->FUN_00719ea0()) {
                FUN_003f39c4();
            }
            break;
    }
}

void ClimbWallHigh::vf2C(uCharaBase* chara) {
    switch (FUN_006e5428()) {
        case 0:
            if (!chara->FUN_00415bb0()) {
                FUN_003f39a4(1);
            }
            break;
        case 1:
            if (chara->getMotion(0)->FUN_00719ea0()) {
                FUN_003f39c4();
            }
            break;
    }
}

void JumpDownLowState::vf2C(uCharaBase* chara) {
    switch (FUN_006e5428()) {
        case 0:
            if (!chara->FUN_00415bb0()) {
                FUN_003f39a4(1);
            }
            break;
        case 1:
            if (chara->getMotion(0)->FUN_00719ea0()) {
                FUN_003f39c4();
            }
            break;
    }
}

void ClimbOver::vf2C(uCharaBase* chara) {
    switch (FUN_006e5428()) {
        case 0:
            if (!chara->FUN_00415bb0()) {
                FUN_003f39a4(1);
            }
            break;
        case 1:
            if (chara->getMotion(0)->FUN_00719ea0()) {
                FUN_003f39c4();
            }
            break;
    }
}

#ifdef NON_MATCHING
// The property lists match but for the constant data: the original has one more word before their tables, which
// belongs to a function that is not written.
extern f32 DAT_008d5190; // probably the speed of a jump across
extern f32 DAT_008d5194; // probably the falling speed of a jump down

void MoveActionParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mPosition", &mPosition));
    list->FUN_002234b8(MtProperty(this, "mDirection", &mDirection));
    list->FUN_002234b8(MtProperty(this, "mExParam", &mExParam));
}

void EludeState::Param::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "way.x", &way.x));
    list->FUN_002234b8(MtProperty(this, "way.y", &way.y));
}

void ActionCommandParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mTargetSerialID", &mTargetSerialID));
}

void JumpDownState::vf10(MtPropertyList* list) {
    cCharaStateBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "JumpDown_FallSpeed", &DAT_008d5194));
}

void JumpAcrossState::vf10(MtPropertyList* list) {
    cCharaStateBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "JumpSpeed", &DAT_008d5190));
}
#endif

} // namespace app
