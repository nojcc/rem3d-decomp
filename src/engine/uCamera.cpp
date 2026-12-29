#include "engine/MtPropertyList.h"
#include "engine/uCamera.h"

MtObject* uCamera::MyDTI::newInstance() const {
    return 0;
}

uCamera::uCamera() {
    mCameraPos = MtVector3(0.0f, 200.0f, -700.0f);
    mTargetPos = MtVector3(0.0f, 200.0f, 0.0f);
    mCameraUp = MtVector3(0.0f, 1.0f, 0.0f);
    mNearPlane = 16.0f;
    mFarPlane = 4000000.0f;
    mFov = 40.0f;
    mAspect = 1.0f;
}

#ifdef NON_MATCHING
// 0065fd78. Four words off: the registers that hold the name and the address of mTargetPos are swapped.
void uCamera::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Camera", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mCameraPos", &mCameraPos));
    list->FUN_002234b8(MtProperty(this, "mTargetPos", &mTargetPos));
    list->FUN_002234b8(MtProperty(this, "mCameraUp", &mCameraUp));
    list->FUN_002234b8(MtProperty(this, "mNearPlane", &mNearPlane));
    list->FUN_002234b8(MtProperty(this, "mFarPlane", &mFarPlane));
    list->FUN_002234b8(MtProperty(this, "mFov", &mFov));
    list->FUN_002234b8(MtProperty(this, "mAspect", &mAspect));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}
#endif
