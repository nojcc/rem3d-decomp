#include "game/uCameraManage.h"

#include "engine/MtMath.h"
#include "engine/MtPropertyList.h"
#include "engine/sCamera.h"
#include "engine/sMain.h"
#include "game/cCameraBase.h"
#include "game/cCameraProc.h"
#include "game/cMotionCamera.h"
#include "game/sPlayer.h"
#include "game/uPlayer.h"
#include "nex/Unk0039b810.h"

namespace mercs {

uCameraManage::MyDTI uCameraManage::DTI("uCameraManage", dtiOf<uCamera>(), sizeof(uCameraManage), 0, 0, 0, 1);

MT_NEW_INSTANCE(uCameraManage)

inline cCameraBase* uCameraManage::findCamera(u32 no) {
    return static_cast<cCameraBase*>(mCamera.get(no));
}

inline cCameraBase* uCameraManage::getCamera() {
    cCameraBase* camera = 0;
    if (mCameraIdx != -1) {
        camera = findCamera(mCameraIdx);
    }
    return camera;
}

inline cCameraProc* uCameraManage::getProc(u32 no) {
    return static_cast<cCameraProc*>(mProc.get(no));
}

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

s32 uCameraManage::FUN_005bdbb0() {
    if (mCameraIdx == -1) {
        return -1;
    }
    return static_cast<u8>(findCamera(mCameraIdx)->mCameraID);
}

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
// The original tests the camera before looking it up a second time, with one shared null.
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

// The four that follow test what they found once more before they return it: each ends in a compare that nothing
// reads, and where vf24 has FUN_005bdb10 inline, the same test replaces a null by a null.
cCameraBase* uCameraManage::FUN_005bdae0() {
    cCameraBase* found = findCamera(unk150);
    if (!found) {
        return 0;
    }
    return found;
}

cMotionCamera* uCameraManage::FUN_005bdb10() {
    cMotionCamera* found = static_cast<cMotionCamera*>(findCamera(unk154));
    if (!found) {
        return 0;
    }
    return found;
}

cCameraProc* uCameraManage::FUN_005bdb80() {
    cCameraProc* found = getProc(unk184);
    if (!found) {
        return 0;
    }
    return found;
}

cCameraProc* uCameraManage::FUN_005bd318() {
    cCameraProc* found = getProc(unk188);
    if (!found) {
        return 0;
    }
    return found;
}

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

#ifdef NON_MATCHING
// 79 of the original's 410 words differ, and this is 4 words shorter. The original puts the constants 0, 1 and 2 in
// registers at the start and saves two more registers for them, compares the depth level as a float the first time
// where this compares its bits, takes the entries of mProc with branches where this has conditional loads, and
// compares unk154 with mCameraIdx the other way round.
// Runs the current camera and what runs after it, and takes the results for this unit, the other players'
// cameras first as vf20 does.
void uCameraManage::vf24() {
    sPlayer::List& list = sPlayer::getInstance()->unk18;
    for (sPlayer::Iterator it = list.begin(); it != list.end(); it.mpNode = it.mpNode->mpNext) {
        uPlayer* player = it.mpNode->mpObject;
        if (player->isUnkCB0()) {
            uCameraManage* camera = player->FUN_005861c4();
            if (camera != this && !camera->isMove()) {
                if (camera->unk154 == camera->mCameraIdx) {
                    camera->mDeltaTime = mDeltaTime;
                    camera->vf24();
                }
            }
        }
    }
    if (mpParent && mpParent->getBeFlag() != 2 && mpParent->getBeFlag() != 1) {
        mpParent = 0;
    }
    if (mpTarget && mpTarget->getBeFlag() != 2 && mpTarget->getBeFlag() != 1) {
        mpTarget = 0;
    }
    if (isFlag(13)) {
        if (unk130 != -1) {
            if (cCameraBase* previous = findCamera(unk130)) {
                previous->vf1C();
            }
        }
        if (mCameraIdx != -1) {
            if (cCameraBase* current = findCamera(mCameraIdx)) {
                current->vf18();
                DAT_008be7a8->getViewport(0).setDepth(current->mDepthRange, current->mDepthLevel);
            }
        }
    }
    unk130 = mCameraIdx;
    if (mCameraIdx == -1) {
        return;
    }
    cCameraBase* camera = findCamera(mCameraIdx);
    if (!camera) {
        return;
    }
    camera->unk94 = camera->vf40();
    if (mDeltaTime == 0.0f) {
        return;
    }
    f32 time = mDeltaTime / sMain::mpInstance->getFps();
    camera->vf28();
    if (camera->vf2C(time)) {
        camera->vf30();
        unkE8 = camera->mFov;
        unkF0 = camera->mCameraPos;
        unk100 = camera->mCameraUp;
        unk110 = camera->mTargetPos;
        unk120 = camera->mDepthRange;
        unk124 = camera->mDepthLevel;
        unk128 = camera->mDepthBias;
        for (u32 i = 0; i < mProc.mLength; i++) {
            if (cCameraProc* proc = getProc(i)) {
                proc->vf28();
                if (proc->unkA4 && proc->vf2C(time)) {
                    proc->vf30();
                    unkE8 = proc->unkA8;
                    unkF0 = proc->unkB0;
                    unk100 = proc->unkC0;
                    unk110 = proc->unkD0;
                    unk120 = proc->unkE0;
                    unk124 = proc->unkE4;
                    unk128 = proc->unkE8;
                }
            }
        }
        if (isFlag(16)) {
            if (mCruelType < 2) {
                cMotionCamera* other = FUN_005bdb10();
                if (other->FUN_0071259c()) {
                    other->vf3C(other->unkA8.mCut + 0x32);
                }
                mCruelType = 2;
            } else if (mCruelType < 3) {
                cMotionCamera* other = FUN_005bdb10();
                if (other->FUN_0071259c()) {
                    other->vf3C(other->unkA8.mCut + 0x32);
                }
                mCruelType = 3;
            }
        } else {
            mNearPlane = camera->mNearPlane;
            mFarPlane = camera->mFarPlane;
            mFov = unkE8;
            mCameraPos = unkF0;
            mCameraUp = unk100;
            mTargetPos = unk110;
            unk1B0 = unk120;
            unk1B4 = unk124;
            unk1B8 = unk128;
            if (mbInterpDepthEnable) {
                DAT_008be7a8->getViewport(static_cast<u8>(DAT_008aba40)).setDepth(unk1B0, unk1B4);
            }
            camera->vf34();
            for (u32 i = 0; i < mProc.mLength; i++) {
                if (cCameraProc* proc = getProc(i)) {
                    proc->vf34();
                }
            }
        }
    }
    setFlag(12, false);
    setFlag(13, false);
    setFlag(16, false);
    setFlag(14, false);
    setFlag(15, false);
    unk1BD = true;
}
#endif

} // namespace mercs
