#include "engine/uEffectEmitter.h"

#include "engine/MtPropertyList.h"
#include "engine/rEffectList.h"
#include "engine/sEffect.h"
#include "engine/sUnit.h"
#include "engine/uEffect.h"

inline void uEffectEmitter::killEffect() {
    if (unk58) {
        if (unk58->mBeFlag == 2 || unk58->mBeFlag == 1) {
            unk58->vf3C();
        }
        unk58 = 0;
    }
}

inline void uEffectEmitter::releaseEffectList() {
    if (mpEffectList) {
        mpEffectList->FUN_00697960();
        mpEffectList = 0;
    }
}

void uEffectEmitter::setRelationType(u32 type) {
    mRelationType = type;
}

void uEffectEmitter::setChildLifeFrame(u32 frame) {
    mChildLifeFrame = frame;
}

void uEffectEmitter::setChildLoopFrame(u32 frame) {
    mChildLoopFrame = frame;
}

void uEffectEmitter::setChildWaitFrame(u32 frame) {
    mChildWaitFrame = frame;
}

void uEffectEmitter::setEffectDrawMode(u32 mode) {
    mEffectDrawMode = mode;
}

void uEffectEmitter::setCameraConstType(u32 type) {
    mCameraConstType = type;
}

void uEffectEmitter::setParentConstType(u32 type) {
    mParentConstType = type;
}

void uEffectEmitter::setOrder(u32 order) {
    mOrder = order;
}

void uEffectEmitter::setKillNo(u32 no) {
    mKillNo = no;
}

void uEffectEmitter::FUN_00236b20(bool on, u32 no) {
    u32 bit = 1 << (no & 31);
    mGroup = on ? mGroup | bit : mGroup & ~bit;
}

void uEffectEmitter::FUN_002377c4(bool on, u32 no) {
    u32 bit = 1 << (no & 31);
    mMaterial = on ? mMaterial | bit : mMaterial & ~bit;
}

void uEffectEmitter::setEffectMoveLine(u32 line) {
    u32 moveLine = getMoveLine();
    if (line > moveLine) {
        mEffectMoveLine = line;
    } else {
        u32 last = sUnit::getMoveLineNum() - 1;
        if (last > moveLine) {
            mEffectMoveLine = moveLine + 1;
        } else {
            mEffectMoveLine = last;
        }
    }
}

#ifdef NON_MATCHING
// Not matching: the game calls FUN_002383b4, which the compiler here puts inline while nothing else calls it. With a
// second caller, as vf20 is, this form is exact.
void uEffectEmitter::setEffectList(rEffectList* list) {
    if (mpEffectList != list) {
        FUN_002383b4();
    }
    releaseEffectList();
    mpEffectList = list;
    if (mpEffectList) {
        mpEffectList->FUN_00697924();
    }
}
#endif

uEffectEmitter::uEffectEmitter() {
    mEmitFlag = false;
    mEventMode = true;
    mSyncUpdateMode = false;
    mTimerControlMode = false;
    mUGInvalidMode = false;
    mEffectTrans = true;
    mChainResetFlag = false;
    mShowMatrix = false;
    mControlFlag = 0;
    mKillNo = 0;
    mEffectMoveLine = sEffect::mpInstance->vf2C();
    mpEffectList = 0;
    mGroup = mMaterial = -1;
    mpParent = 0;
    mpCamera = 0;
    mParentConstType = 0;
    mCameraConstType = 0;
    mEffectDrawMode = 1;
    unk58 = 0;
    mShowSize = 20.0f;
    mParentNo = -1;
    mOrder = 4;
    mAxisType = 6;
    mRelationType = 0;
    mEndType = 0;
    mLoopFrame = 1;
    mLifeFrame = 0;
    mWaitFrame = 0;
    mChildLoopFrame = 1;
    mChildLifeFrame = 0;
    mChildWaitFrame = 0;
    mPlaySpeed = 1.0f;
    mTimer = 0;
    mParticleScale = 1.0f;
    mParticle3DScale = mGeneratorScale = DAT_008edac0;
    mPos = mOfs = DAT_008edab0;
    mQuat = DAT_008edca0;
    mDir = DAT_008edb00;
}

uEffectEmitter::~uEffectEmitter() {
    killEffect();
    releaseEffectList();
}

void uEffectEmitter::vf18() {
    cUnit::vf18();
    setEffectMoveLine(mEffectMoveLine);
}

void uEffectEmitter::vf3C() {
    if (!isFix() && (mBeFlag == 2 || mBeFlag == 1)) {
        mBeFlag = 3;
    }
    killEffect();
    releaseEffectList();
}

void uEffectEmitter::FUN_002383b4() {
    if (unk58) {
        if (unk58->mBeFlag == 2 || unk58->mBeFlag == 1) {
            switch (mEndType) {
                case 0:
                    unk58->vf68();
                    break;
                case 1:
                    unk58->vf3C();
                    break;
                case 2:
                    unk58->vf74();
                    break;
            }
        }
        unk58 = 0;
    }
}

#ifdef NON_MATCHING
// Not matching: the compiler here allocates the registers for the table and the zero differently
// (5096 bytes to the original 5068).
void uEffectEmitter::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mEmitFlag", &mEmitFlag));
    list->FUN_002234b8(MtProperty(this, "mControlFlag", &mControlFlag));
    list->FUN_002234b8(MtProperty(this, "ResourceFlag", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Group", MtProperty::TYPE_BOOL, &uEffectEmitter::FUN_006c5b4c,
                                  &uEffectEmitter::FUN_00236b20, 0, &uEffectEmitter::FUN_006c5b44,
                                  &uEffectEmitter::FUN_002356e4));
    list->FUN_002234b8(MtProperty(this, "Material", MtProperty::TYPE_BOOL, &uEffectEmitter::FUN_006c5bc4,
                                  &uEffectEmitter::FUN_002377c4, 0, &uEffectEmitter::FUN_006c5b44,
                                  &uEffectEmitter::FUN_002356e4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Resource", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpEffectList", "rEffectList",
                                  reinterpret_cast<MtProperty::GetResource>(&uEffectEmitter::getEffectList),
                                  reinterpret_cast<MtProperty::SetResource>(&uEffectEmitter::setEffectList)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Create", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mEffectMoveLine", MtProperty::TYPE_U32, &uEffectEmitter::getEffectMoveLine,
                                  &uEffectEmitter::setEffectMoveLine));
    list->FUN_002234b8(
        MtProperty(this, "mKillNo", MtProperty::TYPE_U32, &uEffectEmitter::getKillNo, &uEffectEmitter::setKillNo));
    list->FUN_002234b8(MtProperty(this, "mEventMode", &mEventMode));
    list->FUN_002234b8(MtProperty(this, "mSyncUpdateMode", &mSyncUpdateMode));
    list->FUN_002234b8(MtProperty(this, "mTimerControlMode", &mTimerControlMode));
    list->FUN_002234b8(MtProperty(this, "mUGInvalidMode", &mUGInvalidMode));
    list->FUN_002234b8(MtProperty(this, "mpParent", &mpParent, MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mpCamera", &mpCamera, MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mParentConstType", MtProperty::TYPE_U32, &uEffectEmitter::getParentConstType,
                                  &uEffectEmitter::setParentConstType));
    list->FUN_002234b8(MtProperty(this, "mCameraConstType", MtProperty::TYPE_U32, &uEffectEmitter::getCameraConstType,
                                  &uEffectEmitter::setCameraConstType));
    list->FUN_002234b8(
        MtProperty(this, "mOrder", MtProperty::TYPE_U32, &uEffectEmitter::getOrder, &uEffectEmitter::setOrder));
    list->FUN_002234b8(MtProperty(this, "mAxisType", MtProperty::TYPE_U32, &uEffectEmitter::getAxisType,
                                  &uEffectEmitter::setAxisType));
    list->FUN_002234b8(MtProperty(this, "mRelationType", MtProperty::TYPE_U32, &uEffectEmitter::getRelationType,
                                  &uEffectEmitter::setRelationType));
    list->FUN_002234b8(
        MtProperty(this, "mEndType", MtProperty::TYPE_U32, &uEffectEmitter::getEndType, &uEffectEmitter::setEndType));
    list->FUN_002234b8(MtProperty(this, "mLoopFrame", MtProperty::TYPE_U32, &uEffectEmitter::getLoopFrame,
                                  &uEffectEmitter::setLoopFrame));
    list->FUN_002234b8(MtProperty(this, "mLifeFrame", MtProperty::TYPE_U32, &uEffectEmitter::getLifeFrame,
                                  &uEffectEmitter::setLifeFrame));
    list->FUN_002234b8(MtProperty(this, "mWaitFrame", MtProperty::TYPE_U32, &uEffectEmitter::getWaitFrame,
                                  &uEffectEmitter::setWaitFrame));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Control", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mChainResetFlag", &mChainResetFlag));
    list->FUN_002234b8(MtProperty(this, "mEffectTrans", &mEffectTrans));
    list->FUN_002234b8(MtProperty(this, "mEffectDrawMode", MtProperty::TYPE_U32, &uEffectEmitter::getEffectDrawMode,
                                  &uEffectEmitter::setEffectDrawMode));
    list->FUN_002234b8(MtProperty(this, "mParentNo", &mParentNo));
    list->FUN_002234b8(MtProperty(this, "mPlaySpeed", &mPlaySpeed));
    list->FUN_002234b8(MtProperty(this, "mChildLoopFrame", MtProperty::TYPE_U32, &uEffectEmitter::getChildLoopFrame,
                                  &uEffectEmitter::setChildLoopFrame));
    list->FUN_002234b8(MtProperty(this, "mChildLifeFrame", MtProperty::TYPE_U32, &uEffectEmitter::getChildLifeFrame,
                                  &uEffectEmitter::setChildLifeFrame));
    list->FUN_002234b8(MtProperty(this, "mChildWaitFrame", MtProperty::TYPE_U32, &uEffectEmitter::getChildWaitFrame,
                                  &uEffectEmitter::setChildWaitFrame));
    list->FUN_002234b8(MtProperty(this, "mTimer", &mTimer));
    list->FUN_002234b8(MtProperty(this, "mParticleScale", &mParticleScale));
    list->FUN_002234b8(MtProperty(this, "mParticle3DScale", &mParticle3DScale));
    list->FUN_002234b8(MtProperty(this, "mGeneratorScale", &mGeneratorScale));
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos));
    list->FUN_002234b8(MtProperty(this, "mOfs", &mOfs));
    list->FUN_002234b8(MtProperty(this, "mQuat", &mQuat));
    list->FUN_002234b8(MtProperty(this, "mAngle", MtProperty::TYPE_VECTOR3, &uEffectEmitter::getAngle,
                                  &uEffectEmitter::setAngle, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mDir", &mDir));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mShowMatrix", &mShowMatrix));
    list->FUN_002234b8(MtProperty(this, "mShowSize", &mShowSize));
}
#endif

MT_NEW_INSTANCE(uEffectEmitter)
