#include "game/uCameraManage.h"
#include "game/sPlayer.h"
#include "game/uPlayer.h"
#include "nex/Unk0039b810.h"

namespace mercs {

uCameraManage::MyDTI uCameraManage::DTI("uCameraManage", dtiOf<uCamera>(), sizeof(uCameraManage), 0, 0, 0, 1);

// Updates this camera and, first, the other players' cameras that are not being moved.
void uCameraManage::vf20() {
    sPlayer::List& list = sPlayer::getInstance()->unk18;
    for (sPlayer::Iterator it = list.begin(); it != list.end(); it.mpNode = it.mpNode->mpNext) {
        uPlayer* player = it.mpNode->mpObject;
        if (player->isUnkCB0()) {
            uCameraManage* camera = player->FUN_005861c4();
            if (camera != this && !camera->isMove()) {
                s32 no = camera->unk154;
                if (camera->mCameraIdx == no) {
                    camera->mDeltaTime = mDeltaTime;
                    camera->vf20();
                }
            }
        }
    }
    uCamera::vf20();
    if (!(mFlag[0] & 0x20)) {
        vf48();
    }
}

} // namespace mercs
