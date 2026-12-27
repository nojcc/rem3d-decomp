#include "engine/uEffectEmitter.h"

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
// Not matching: the game calls FUN_002383b4, which the compiler here puts inline while nothing else calls it.
void uEffectEmitter::setEffectList(rEffectList* list) {
    if (mpEffectList != list) {
        FUN_002383b4();
    }
    releaseEffectList();
    mpEffectList = list;
    if (list) {
        list->FUN_00697924();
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

MT_NEW_INSTANCE(uEffectEmitter)
