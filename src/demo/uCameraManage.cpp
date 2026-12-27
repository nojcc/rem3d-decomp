#include "demo/uCameraManage.h"
#include "demo/sPlayer.h"
#include "nex/Unk0039b810.h"

namespace app {

uCameraManage::MyDTI uCameraManage::DTI("uCameraManage", dtiOf<uCamera>(), sizeof(uCameraManage), 0, 0, 0, 2);

// Updates this camera and, first, the other players' cameras that are not being moved.
void uCameraManage::vf20() {
    sPlayer::List& list = sPlayer::getInstance()->unk18;
    for (sPlayer::Iterator it = list.begin(); it != list.end(); it.mpNode = it.mpNode->mpNext) {
        Unk00418ca0* player = it.mpNode->mpObject;
        if (player->isUnkCB0()) {
            uCameraManage* camera = player->FUN_00418ca0();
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

} // namespace app
