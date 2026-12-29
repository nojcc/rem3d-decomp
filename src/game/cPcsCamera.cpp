#include "game/cPcsCamera.h"

#include "engine/MtPropertyList.h"
#include "game/uCameraManage.h"

namespace mercs {

#ifdef NON_MATCHING
// The original's constant table starts with a zero word that nothing reads.
void cPcsCamera::vf10(MtPropertyList* list) {
    cCameraBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mCurrentCamera", mCurrentCamera));
    list->FUN_002234b8(MtProperty(this, "mDefaultCamera", mDefaultCamera));
    list->FUN_002234b8(MtProperty(this, "mTargetCamera", mTargetCamera));
    list->FUN_002234b8(MtProperty(this, "mpInterp", &mpInterp));
}

void cPcsCamera::cPcsCameraParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mFuncFlag", &mFuncFlag));
    list->FUN_002234b8(MtProperty(this, "\"ROLL R\" Param", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    {
        list->FUN_002234b8(MtProperty(this, "mRollR_AcNum", &mRollR_AcNum));
        list->FUN_002234b8(MtProperty(this, "mRollAngleR", &mRollAngleR));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\"ROLL L\" Param", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    {
        list->FUN_002234b8(MtProperty(this, "mRollL_AcNum", &mRollL_AcNum));
        list->FUN_002234b8(MtProperty(this, "mRollAngleL", &mRollAngleL));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\"ROLL U\" Param", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    {
        list->FUN_002234b8(MtProperty(this, "mRollU_AcNum", &mRollU_AcNum));
        list->FUN_002234b8(MtProperty(this, "mRollAngleU", &mRollAngleU));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\"ROLL D\" Param", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    {
        list->FUN_002234b8(MtProperty(this, "mRollD_AcNum", &mRollD_AcNum));
        list->FUN_002234b8(MtProperty(this, "mRollAngleD", &mRollAngleD));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void cPcsCamera::cCameraBaseParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Camera Param", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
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

MT_NEW_INSTANCE(cPcsCamera)

cPcsCamera::cCameraBaseParam::cCameraBaseParam()
    : mFarPlane(4000000.0f), mNearPlane(16.0f), mFov(40.0f), mCameraPos(DAT_008edab0), mCameraUp(DAT_008edaf0),
      mTargetPos(DAT_008edb00) {
}

cPcsCamera::cCameraBaseParam::~cCameraBaseParam() {
}

rCameraBase* cPcsCamera::vf38() {
    return 0;
}

MtObject* cPcsCamera::vf44() {
    return mpInterp;
}

#ifdef NON_MATCHING
// The flag is tested with conditional loads here, and two registers are swapped.
void cPcsCamera::vf18() {
    mFov = mDefaultCamera.mFov;
    mCameraPos = mDefaultCamera.mCameraPos;
    mCameraUp = mDefaultCamera.mCameraUp;
    mTargetPos = mDefaultCamera.mTargetPos;
    unk19C = false;
    unk1A0 = 0.0f;
    unk1A4 = 0.0f;
    unk1A8 = 0.0f;
    unk1AC = 0.0f;
    unk1B0 = 0.0f;
    if (unk48 != 0 && unk48->isFlag(4)) {
        unkA4 = false;
        unk48->setFlag(4, false);
    } else {
        unkA4 = true;
    }
}
#endif

void cPcsCamera::vf1C() {
    if (unk48 != 0 && !unkA4) {
        unk48->setFlag(4, true);
    }
}

cPcsCamera::cPcsCamera(uCameraManage* manage)
    : cCameraBase(4, manage), unkA4(false), mpInterp(0), unk198(0), unk19C(false), unk1A0(0.0f), unk1A4(0.0f),
      unk1A8(0.0f), unk1AC(0.0f), unk1B0(0.0f) {
}

cPcsCamera::~cPcsCamera() {
}

} // namespace mercs
