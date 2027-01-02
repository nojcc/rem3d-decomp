#include "game/cWindowState.h"
#include "game/uCameraManage.h"
#include "game/uPlayer.h"

namespace mercs {

MT_NEW_INSTANCE(PlayerJumpOut)

PlayerJumpOut::~PlayerJumpOut() {
}

void PlayerJumpOut::vf28(uCharaBase* chara) {
    switch (FUN_006ffb90()) {
        case 0: {
            uModel::Motion* motion = chara->getMotion(0);
            if (motion->getPrevFrame() >= 25.0f) {
                chara->mStageAdj->setUnk04(true);
                chara->mStageAdj->setUnk130(true);
            }
            if (motion->FUN_00719ea0()) {
                FUN_0050c860(1);
            }
            break;
        }
        case 1:
            FUN_0050c860(0);
            FUN_0050c880();
            break;
    }
    EventStateBase::vf28(chara);
}

void PlayerJumpOut::vf30(uCharaBase* chara) {
    EventStateBase::vf30(chara);
    uPlayer* player = static_cast<uPlayer*>(chara);
    if (!chara->mStageAdj->unk04) {
        chara->mStageAdj->putUnk130(true);
    }
    chara->mStageAdj->setUnk04(true);
    chara->mStageAdj->putUnk130(true);
    if (uCameraManage* camera = player->FUN_005861c4()) {
        camera->FUN_005be9a4(0, true);
    }
    chara->mObjectAdj->FUN_005e8eac(8, -1);
    chara->mAttackCollision->FUN_005ed954(false);
}

MT_NEW_INSTANCE(PlayerClimbOver)

PlayerClimbOver::~PlayerClimbOver() {
}

void PlayerClimbOver::vf28(uCharaBase* chara) {
    uPlayer* player = static_cast<uPlayer*>(chara);
    switch (FUN_006ffb90()) {
        case 0:
            if (player->getMotion(0)->FUN_00719ea0()) {
                FUN_0050c860(1);
            }
            break;
        case 1:
            FUN_0050c860(0);
            FUN_0050c880();
            break;
    }
    EventStateBase::vf28(chara);
}

void PlayerClimbOver::vf30(uCharaBase* chara) {
    EventStateBase::vf30(chara);
    uPlayer* player = static_cast<uPlayer*>(chara);
    if (!chara->mStageAdj->unk04) {
        chara->mStageAdj->putUnk130(true);
    }
    chara->mStageAdj->setUnk04(true);
    chara->mStageAdj->putUnk130(true);
    if (uCameraManage* camera = player->FUN_005861c4()) {
        camera->FUN_005be9a4(0, true);
    }
    chara->mObjectAdj->FUN_005e8eac(8, -1);
    chara->mAttackCollision->FUN_005ed954(false);
}

MT_NEW_INSTANCE(PlayerJumpOut2F)

PlayerJumpOut2F::~PlayerJumpOut2F() {
}

void PlayerJumpOut2F::vf30(uCharaBase* chara) {
    EventStateBase::vf30(chara);
    uPlayer* player = static_cast<uPlayer*>(chara);
    if (!chara->mStageAdj->unk04) {
        chara->mStageAdj->putUnk130(true);
    }
    chara->mStageAdj->setUnk04(true);
    chara->mStageAdj->putUnk130(true);
    if (uCameraManage* camera = player->FUN_005861c4()) {
        camera->FUN_005be9a4(0, true);
    }
    chara->mObjectAdj->FUN_005e8eac(8, -1);
    chara->mAttackCollision->FUN_005ed954(false);
}

} // namespace mercs
