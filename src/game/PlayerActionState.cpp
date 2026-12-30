// The states of a player's actions. One original file: one static initialiser registers these classes. The
// file's name is a guess. The registrations are not here yet: the initialiser also sets the pointers of systems
// to zero that only functions that are not written use.
#include "game/PlayerActionState.h"

#include "game/cSwitchParts.h"
#include "game/uCharaBase.h"
#include "game/uPlayer.h"

namespace mercs {

MT_NEW_INSTANCE(MoveActionParam)
MT_NEW_INSTANCE(ClimbWallLow)
MT_NEW_INSTANCE(ClimbWallHigh)
MT_NEW_INSTANCE(ClimbOver)
MT_NEW_INSTANCE(FlyOut)
MT_NEW_INSTANCE(JumpDownState)
MT_NEW_INSTANCE(JumpDownLowState)
MT_NEW_INSTANCE(JumpAcrossState)
MT_NEW_INSTANCE(ClimbLadderState)
MT_NEW_INSTANCE(ActionCommandParam)
MT_NEW_INSTANCE(BlowActionCommandState)
MT_NEW_INSTANCE(GrappleActionCommandState)

LowerStateBase::~LowerStateBase() {
}

void LowerStateBase::vf20(uCharaBase* chara) {
}

void LowerStateBase::vf24(uCharaBase* chara) {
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
    if (FUN_006ffb90() == 2) {
        LowerStateBase::vf1C(chara);
    }
}

void ClimbWallLow::vf2C(uCharaBase* chara) {
    switch (FUN_006ffb90()) {
        case 0:
            if (!static_cast<uPlayer*>(chara)->FUN_0058322c()) {
                FUN_0050c860(1);
            }
            break;
        case 1:
            if (chara->getMotion(0)->FUN_00719ea0()) {
                FUN_0050c880();
            }
            break;
    }
}

void ClimbWallHigh::vf2C(uCharaBase* chara) {
    switch (FUN_006ffb90()) {
        case 0:
            if (!static_cast<uPlayer*>(chara)->FUN_0058322c()) {
                FUN_0050c860(1);
            }
            break;
        case 1:
            if (chara->getMotion(0)->FUN_00719ea0()) {
                FUN_0050c880();
            }
            break;
    }
}

void JumpDownLowState::vf2C(uCharaBase* chara) {
    switch (FUN_006ffb90()) {
        case 0:
            if (!static_cast<uPlayer*>(chara)->FUN_0058322c()) {
                FUN_0050c860(1);
            }
            break;
        case 1:
            if (chara->getMotion(0)->FUN_00719ea0()) {
                FUN_0050c880();
            }
            break;
    }
}

void ClimbOver::vf2C(uCharaBase* chara) {
    switch (FUN_006ffb90()) {
        case 0:
            if (!static_cast<uPlayer*>(chara)->FUN_0058322c()) {
                FUN_0050c860(1);
            }
            break;
        case 1:
            if (chara->getMotion(0)->FUN_00719ea0()) {
                FUN_0050c880();
            }
            break;
    }
}

void GrappleActionCommandState::vf30(uCharaBase* chara) {
    uPlayer* player = static_cast<uPlayer*>(chara);
    player->FUN_005839d4(this);
    player->FUN_00586114(0);
    player->FUN_005860a4(0);
    player->mAttackCollision->FUN_005ed954(false);
    uItem* item = player->mItemPack->vf18(player->mItemPack->unk2C);
    if (item) {
        item->putDraw(true);
    }
    player->mStageAdj->putUnk70(true);
    player->mStageAdj->unk4C = unk20;
    player->mStageAdj->unk50 = unk24;
    player->mObjectAdj->FUN_005e8eac(8, -1);
    player->FUN_00586568();
    player->mSwitchParts->unk08 = 1;
    player->unkED8 = 0;
    player->FUN_00587730(FUN_0056a0f0(player->FUN_006fc83c(), unk14));
}

} // namespace mercs
