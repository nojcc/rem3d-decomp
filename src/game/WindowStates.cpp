#include "game/WindowStates.h"
#include "game/uCameraManage.h"
#include "game/uPlayer.h"

namespace mercs {

MT_NEW_INSTANCE(PlayerJumpOut)

PlayerJumpOut::~PlayerJumpOut() {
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

} // namespace mercs
