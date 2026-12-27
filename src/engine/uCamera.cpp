#include "engine/uCamera.h"

MtObject* uCamera::Dti::newInstance() const {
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
