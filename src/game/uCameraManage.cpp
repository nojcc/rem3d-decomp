#include "game/uCameraManage.h"

#include "engine/MtMath.h"
#include "engine/MtPropertyList.h"
#include "game/cCameraBase.h"
#include "game/sPlayer.h"
#include "game/uPlayer.h"
#include "nex/Unk0039b810.h"

namespace mercs {

uCameraManage::MyDTI uCameraManage::DTI("uCameraManage", dtiOf<uCamera>(), sizeof(uCameraManage), 0, 0, 0, 1);

MT_NEW_INSTANCE(uCameraManage)

s32 uCameraManage::FUN_005bd1e0() {
    return mCameraIdx;
}

void uCameraManage::FUN_005bdb40(s32 cameraIdx) {
    changeCamera(cameraIdx);
}

void uCameraManage::FUN_005bd1e8(u32 arg) {
    changeCamera(arg);
}

#ifdef NON_MATCHING
// The original finds the member pointers 4 bytes further into the unit's constants, which hold a word before them
// that nothing here emits, and swaps two registers at mFlag.
void uCameraManage::vf10(MtPropertyList* list) {
    uCamera::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Coord", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpParent", reinterpret_cast<MtObject**>(&mpParent), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mParentNo", &mParentNo));
    list->FUN_002234b8(MtProperty(this, "mpTarget", reinterpret_cast<MtObject**>(&mpTarget), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mTargetNo", &mTargetNo));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "Control", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPadNo", &mPadNo));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Status", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mCameraIdx", MtProperty::TYPE_S32, &uCameraManage::FUN_005bd1e0,
                                  &uCameraManage::FUN_005bdb40));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mCamera", mCamera));
    list->FUN_002234b8(MtProperty(this, "mProc", mProc));
    list->FUN_002234b8(MtProperty(this, "mFlag", mFlag));
    list->FUN_002234b8(MtProperty(this, "mCruelType", &mCruelType));
    list->FUN_002234b8(MtProperty(this, "mCameraPitch", &mCameraPitch));
    list->FUN_002234b8(MtProperty(this, "mSlopePitch", &mSlopePitch));
    list->FUN_002234b8(MtProperty(this, "mSlopePitchBak", &mSlopePitchBak));
    list->FUN_002234b8(MtProperty(this, "mLerpSec", &mLerpSec));
    list->FUN_002234b8(MtProperty(this, "mSurveyAngle", &mSurveyAngle));
    list->FUN_002234b8(MtProperty(this, "mbInterpDepthEnable", &mbInterpDepthEnable));
}
#endif

cCameraBase* uCameraManage::FUN_005becf0(u32 no) {
    if (no >= mCamera.mLength) {
        return 0;
    }
    if (!mCamera.mpArray[no]) {
        return 0;
    }
    return static_cast<cCameraBase*>(mCamera.mpArray[no]);
}

#ifdef NON_MATCHING
// 7 words off: the original keeps the camera found in another register.
s32 uCameraManage::FUN_005bdbb0() {
    if (mCameraIdx == -1) {
        return -1;
    }
    u32 no = mCameraIdx;
    cCameraBase* camera = 0;
    if (no < mCamera.mLength) {
        if (mCamera.mpArray[no]) {
            camera = static_cast<cCameraBase*>(mCamera.mpArray[no]);
        }
    }
    return static_cast<u8>(camera->mCameraID);
}
#endif

#ifdef NON_MATCHING
// The original looks the camera up again where this is shorter, and allocates registers differently.
void uCameraManage::FUN_005bd228(s32 cameraIdx, s32 cameraNo) {
    s32 current = -1;
    if (getCamera()) {
        current = getCamera()->vf40();
    }
    if (mCameraIdx == cameraIdx && current == cameraNo) {
        return;
    }
    FUN_005bdb40(cameraIdx);
    if (mCameraIdx != -1) {
        if (cCameraBase* camera = getCamera()) {
            camera->vf3C(cameraNo);
        }
    }
}
#endif

#ifdef NON_MATCHING
// The original tests the camera before looking it up a second time; the lookups are not reproduced yet.
MtMatrix uCameraManage::vf40() {
    MtMatrix out;
    if (getCamera()) {
        getCamera()->vf4C(&out);
    } else {
        out.FUN_0066c6f8(mCameraPos, mTargetPos, mCameraUp);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
// Differs as vf40 does.
MtMatrix uCameraManage::vf44() {
    MtMatrix out;
    if (getCamera()) {
        getCamera()->vf50(&out);
    } else {
        out.FUN_0066d114(mNearPlane, mFarPlane, mFov * MT_DEG_TO_RAD, mAspect);
    }
    return out;
}
#endif

void uCameraManage::vf18() {
    cUnit::vf18();
}

uCameraManage::uCameraManage(s32 arg) : mCamera(false), mProc(false) {
    mFlag[0] = 0;
    FUN_005be48c();
    unkD0 = arg;
}

uCameraManage::~uCameraManage() {
    mCamera.deleteAll();
    mProc.deleteAll();
}

#ifdef NON_MATCHING
// 3 words off: the original holds the address of DAT_008be5b0 in r1.
void uCameraManage::FUN_005be48c() {
    unkD0 = -1;
    mpParent = 0;
    mParentNo = -1;
    mpTarget = 0;
    mTargetNo = -1;
    mPadNo = -1;
    unkE8 = 40.0f;
    unkF0 = DAT_008edab0;
    unk100 = DAT_008edaf0;
    unk110 = DAT_008edb00;
    mCameraIdx = -1;
    unk130 = -1;
    mCamera.deleteAll();
    unk148 = -1;
    unk14C = -1;
    unk150 = -1;
    unk154 = -1;
    unk158 = -1;
    unk15C = -1;
    mProc.deleteAll();
    unk174 = -1;
    unk178 = -1;
    unk17C = -1;
    unk180 = -1;
    unk184 = -1;
    unk188 = -1;
    mFlag[0] = 0;
    mCruelType = 0;
    mCameraPitch = 0.0f;
    mSlopePitch = 0.0f;
    mSlopePitchBak = 0.0f;
    mLerpSec = 0.2f;
    mSurveyAngle = MtVector2(DAT_008be5b0.x, DAT_008be5b0.y);
    unk1B0 = 5.0f;
    unk1B4 = 36.0f;
    unk1B8 = 1.0f;
    mbInterpDepthEnable = false;
    unk1BD = false;
}
#endif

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
