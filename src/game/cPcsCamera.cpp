#include "game/cPcsCamera.h"

#include "engine/MtPropertyList.h"

namespace mercs {

#ifdef NON_MATCHING
void cPcsCamera::vf10(MtPropertyList* list) {
    cCameraBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mCurrentCamera", mCurrentCamera));
    list->FUN_002234b8(MtProperty(this, "mDefaultCamera", mDefaultCamera));
    list->FUN_002234b8(MtProperty(this, "mTargetCamera", mTargetCamera));
    list->FUN_002234b8(MtProperty(this, "mpInterp", &mpInterp));
}

void cPcsCamera::cPcsCameraParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mFuncFlag", &mFuncFlag));
    list->FUN_002234b8(MtProperty(this, "\"ROLL R\" Param", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "mRollR_AcNum", &mRollR_AcNum));
        list->FUN_002234b8(MtProperty(this, "mRollAngleR", &mRollAngleR));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\"ROLL L\" Param", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "mRollL_AcNum", &mRollL_AcNum));
        list->FUN_002234b8(MtProperty(this, "mRollAngleL", &mRollAngleL));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\"ROLL U\" Param", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "mRollU_AcNum", &mRollU_AcNum));
        list->FUN_002234b8(MtProperty(this, "mRollAngleU", &mRollAngleU));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\"ROLL D\" Param", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "mRollD_AcNum", &mRollD_AcNum));
        list->FUN_002234b8(MtProperty(this, "mRollAngleD", &mRollAngleD));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void cPcsCamera::cCameraBaseParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Camera Param", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "mFarPlane", &mFarPlane));
        list->FUN_002234b8(MtProperty(this, "mNearPlane", &mNearPlane));
        list->FUN_002234b8(MtProperty(this, "mFov", &mFov));
        list->FUN_002234b8(MtProperty(this, "mCameraPos", &mCameraPos));
        list->FUN_002234b8(MtProperty(this, "mCameraUp", &mCameraUp));
        list->FUN_002234b8(MtProperty(this, "mTargetPos", &mTargetPos));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

cPcsCamera::cPcsCameraParam::cPcsCameraParam() {
    mFuncFlag = 0;
    mRollR_AcNum = 0;
    mRollAngleR = 0.0f;
    mRollL_AcNum = 0;
    mRollAngleL = 0.0f;
    mRollU_AcNum = 0;
    mRollAngleU = 0.0f;
    mRollD_AcNum = 0;
    mRollAngleD = 0.0f;
}

cPcsCamera::cPcsCameraParam::~cPcsCameraParam() {
}

MT_NEW_INSTANCE(cPcsCamera::cPcsCameraParam)

} // namespace mercs
