#include "game/cFreeCamera.h"

#include "engine/MtPropertyList.h"
#include "game/uCameraManage.h"

namespace mercs {

MT_NEW_INSTANCE(cFreeCamera)

cFreeCamera::MyDTI cFreeCamera::DTI("cFreeCamera", dtiOf<cCameraBase>(), sizeof(cFreeCamera), 0, 0, 0, 1);

cFreeCamera::cFreeCamera(uCameraManage* manage)
    : cCameraBase(5, manage), mCtrlSpeed(400.0f, 100.0f, 400.0f), mRotateSpeed(400.0f, 400.0f, 0.0f) {
}

cFreeCamera::~cFreeCamera() {
}

void cFreeCamera::vf10(MtPropertyList* list) {
    cCameraBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mCtrlSpeed", &mCtrlSpeed));
    list->FUN_002234b8(MtProperty(this, "mRotateSpeed", &mRotateSpeed));
}

void cFreeCamera::vf18() {
    unk48->FUN_005be9a4(0, false);
    unk48->FUN_005be9a4(1, false);
    unk48->FUN_005be9a4(12, true);
    mFov = 45.0f;
}

void cFreeCamera::vf1C() {
    unk48->FUN_005be9a4(12, true);
}

rCameraBase* cFreeCamera::vf38() {
    return FUN_005b5bb8();
}

} // namespace mercs
