// What players, enemies and weapons have in common.
#include "game/uCharaBase.h"
#include "engine/uSoundStream.h"
#include "engine/rLtSoundRequest.h"
#include "engine/rSoundAttributeSe.h"
#include "engine/rSoundMotionSe.h"
#include "game/classId.h"
#include "game/cAttackParam.h"
#include "game/cCameraCumberControl.h"
#include "game/cCharaEffect.h"
#include "game/cCharaStateManager.h"
#include "game/cFightCollision.h"
#include "game/cHitInfoPool.h"
#include "game/cNetInterpMove.h"
#include "game/cObjectAdjust.h"
#include "game/cSkipModel.h"
#include "game/cStageAdjust.h"
#include "game/cSwitchParts.h"
#include "game/rAttackParam.h"
#include "game/rCollisionAdjust.h"
#include "game/rEffectListTable.h"
#include "game/rEffectParamList.h"
#include "game/cZoneUser.h"
#include "game/uPlayer.h"
#include "game/uBioSoundMotionSe.h"
#include "game/uEnemyThink.h"

#include <string.h>

namespace mercs {

MT_NEW_INSTANCE(uCharaBase)

u32 uCharaBase::FUN_006fc83c() const {
    if ((getDTI()->mID & 0xf0000000) == 0x80000000) {
        return getDTI()->mID;
    }
    return unkCB8;
}

bool uCharaBase::FUN_006fc884() const {
    return unkCC0 == 0 || unkCC0 == 3;
}

bool uCharaBase::FUN_006fcb10() const {
    return unkCC0 != 0 && unkCC0 != 3;
}

MtVector3 uCharaBase::vfA0() const {
    return getPos() + MtVector3(0.0f, 150.0f, 0.0f);
}

bool uCharaBase::vfA4() const {
    if (isFlag(2)) {
        return true;
    }
    return false;
}

u32 uCharaBase::vfB0() const {
    return 0xffff;
}

bool uCharaBase::vf68(u32 layer, u32 no, u32 attr, f32 interp, f32 frame, f32 speed) {
    if ((mNetInterpMove->unk84 & 2) && layer == 0 &&
        !(isPlayerId(FUN_006fc83c()) && static_cast<uPlayer*>(this)->mLowerStatus == 8)) {
        return false;
    }
    return uModel::vf68(layer, no, attr, interp, frame, speed);
}

bool uCharaBase::vf74(cResource* resource, u32 no) {
    if (isA<rAttackParam>(resource)) {
        mAttackParam->FUN_005ad400(static_cast<rAttackParam*>(resource));
        return true;
    }
    if (isA<rCollisionAdjust>(resource)) {
        const char* use = strrchr(resource->mPath, '_');
        if (use) {
            use++;
            if (!strcmp(use, "obj")) {
                if (mObjectAdj->FUN_005e80d0(static_cast<rCollisionAdjust*>(resource), this)) {
                    return true;
                }
            } else if (!strcmp(use, "atk")) {
                if (mAttackCollision->FUN_005ec39c(static_cast<rCollisionAdjust*>(resource), this, 0, 0)) {
                    return true;
                }
            } else if (!strcmp(use, "dmg")) {
                if (mDamageCollision->FUN_005ec39c(static_cast<rCollisionAdjust*>(resource), this, 0, 0)) {
                    return true;
                }
            } else if (!strcmp(use, "bdg")) {
                if (mBoundingDamageCollision->FUN_005ec39c(static_cast<rCollisionAdjust*>(resource), this, 0, 0)) {
                    return true;
                }
            }
        }
        return false;
    }
    if (isA<rSwitchParts>(resource)) {
        mSwitchParts->FUN_00501a10(static_cast<rSwitchParts*>(resource));
        return true;
    }
    if (isA<rSoundMotionSe>(resource)) {
        mMotionSe->FUN_0023a5c4(static_cast<rSoundMotionSe*>(resource));
        return true;
    }
    if (isA<rSoundAttributeSe>(resource)) {
        mMotionSe->FUN_005ac8f4(static_cast<rSoundAttributeSe*>(resource));
        return true;
    }
    if (isA<rLtSoundRequest>(resource)) {
        mMotionSe->FUN_005ad0e0(static_cast<rLtSoundRequest*>(resource));
        return true;
    }
    if (isA<rEffectListTable>(resource)) {
        mCharaEffect->FUN_005c64e8(static_cast<rEffectListTable*>(resource));
    }
    if (isA<rEffectParamList>(resource)) {
        const char* use = strrchr(resource->mPath, '_');
        if (use) {
            use++;
            if (!strcmp(use, "mot")) {
                mCharaEffect->FUN_005c6588(0, static_cast<rEffectParamList*>(resource));
            } else if (!strcmp(use, "pre")) {
                mCharaEffect->FUN_005c6588(1, static_cast<rEffectParamList*>(resource));
            }
        }
    }
    return uGameModel::vf74(resource, no);
}

void uCharaBase::vf78() {
    if (!isItemId(FUN_006fc83c()) && !isWeaponId(FUN_006fc83c())) {
        mStateManager->FUN_00518164(this, new (16) uCallThink);
        mStateManager->FUN_00517a84(unkCC0);
    }
    mStageAdj->FUN_005e7ae4(40.0f, 40.0f, DAT_008edab0, this, 3, 0x3fffffff, 0, -981.0f);
    u32 id = getDTI()->mID;
    u32 category = getIdCategory(id);
    if (isPlayerId(id)) {
        mStageAdj->unk44 = 0x40;
    } else if (isEnemyId(id)) {
        if (getIdKind(id) == ID_MAJINI_BIGMAN) {
            mStageAdj->unk44 = 0x100;
        } else if (getIdKind(id) == ID_MERCE_POPOKARIMU) {
            mStageAdj->unk44 = 0x200;
        } else if (getIdKind(id) == getIdKind(ID_MERCE_BUI_KICHWA)) {
            mStageAdj->unk44 = 0x400;
        } else {
            mStageAdj->unk44 = 0x80;
        }
    }
    mSwitchParts->FUN_00502144(this);
    mSkipModel->FUN_004ebc30();
    mMotionSe->vf18();
    mStream->vf18();
    if (category == ID_CATEGORY_PLAYER || category == ID_CATEGORY_ENEMY) {
        unkCB0.set(3);
    }
    mZoneUser->vf18(this);
    if (isPlayerId(getDTI()->mID)) {
        mZoneUser->FUN_004eaf40(0);
    } else if (isEnemyId(getDTI()->mID)) {
        mZoneUser->FUN_004eaf40(1);
    } else if (isItemId(getDTI()->mID) || isWeaponId(getDTI()->mID) ||
               getIdCategory(getDTI()->mID) == ID_CATEGORY_UNK6) {
        mZoneUser->FUN_004eaf40(2);
    }
    if (isFlag(0x80) && unkCBC != 0xffffffff) {
        u32 serial = unkCBC;
        cNetSyncData* data = new (16) cNetSyncData(this, serial + 1000);
        data->unk64 = 1.0f;
        unkD28.reset(data);
        mStateManager->FUN_005180e4(new (16) Unk00517414(this, serial + 2024));
        if (isEnemyId(FUN_006fc83c())) {
            mStageAdj->FUN_005e7a00(serial);
        }
    }
    mCameraCumberControl->FUN_00525960(this);
    if (isEnemyId(FUN_006fc83c()) || isPlayerId(FUN_006fc83c()) || isWeaponId(FUN_006fc83c())) {
        mCameraCumberControl->FUN_00525f54(true);
    }
}

f32 uCharaBase::vf98(const Unk00498bf0& hit) {
    return hit.unk48;
}

f32 uCharaBase::FUN_004ed0f8(f32 value) {
    f32 vitality = mVitality + value;
    if (vitality < 0.0f) {
        vitality = 0.0f;
    }
    if (mMaxVitality < vitality) {
        vitality = mMaxVitality;
    }
    mVitality = static_cast<f32>(static_cast<s32>(vitality));
    return vitality;
}

u32 uCharaBase::vf94(const Unk00498bf0& hit) {
    return 2;
}

void uCharaBase::vfAC(u32 no) {
    if (unkCC0 == 3 && no != 3) {
        mNetInterpMove->FUN_005065c0(0);
    }
    mStateManager->FUN_00517a84(no);
    unkCC0 = no;
}

void uCharaBase::vf2C(cDraw* context) {
    uBaseModel::vf2C(context);
    if (!isFlag(0x10)) {
        mStageAdj->unkEmpty();
        mObjectAdj->vf18();
        mAttackCollision->vf18();
        mDamageCollision->vf18();
        mBoundingDamageCollision->vf18();
    }
}

void uCharaBase::vf3C() {
    if (!isFix() && (mBeFlag == 2 || mBeFlag == 1)) {
        mBeFlag = 3;
    }
    mMotionSe->vf3C();
    mStream->vf3C();
    mStateManager->FUN_00518108();
    if (unkD28.get()) {
        unkD28->FUN_0025ebe8();
        unkD28.reset();
    }
}

void uCharaBase::vf28() {
}

// NON_MATCHING: 15 words off, 4 bytes short. The original adds unkCD0 in other registers and takes its address twice.
#ifdef NON_MATCHING
void uCharaBase::vf90() {
    MtVector3 pos = mPos;
    pos += unkCD0;
    mPos = pos;
    unkCD0 = DAT_008edab0;
    if (!isFlag(0x10)) {
        mObjectAdj->FUN_005e8fac();
    }
    mSwitchParts->FUN_0050212c();
    if (!isFlag(0x10)) {
        mHitInfoPool->FUN_00498db0();
        mAttackCollision->runIfOn();
        if (mBoundingDamageCollision->unk04) {
            mBoundingDamageCollision->runIfOn();
        } else {
            mDamageCollision->runIfOn();
        }
    }
}
#endif

const char* uCharaBase::getName() {
    return cUnit::getName();
}

void uCharaBase::vf7C() {
}

void uCharaBase::vfB8(const Unk00498bf0& hit, uCharaBase* target) {
}

void uCharaBase::vfBC(const Unk00498bf0& hit) {
}

uCharaBase::cNetSyncData::~cNetSyncData() {
}

// NON_MATCHING: 16 words off. Only the registers of the two sums of vectors differ.
#ifdef NON_MATCHING
void uCharaBase::vf24() {
    uBaseModel::vf24();
    unkCE8 = 0;
    uCharaBase* parent = static_cast<uCharaBase*>(mpParent);
    if (!parent) {
        if (!isFlag(0x10)) {
            MtVector3 pos = mPos;
            mObjectAdj->FUN_005e83f8(&pos);
            mPos = pos;
            if (!mSkipModel->unk10) {
                mStageAdj->FUN_005e6eb8(&pos);
                mPos = pos;
                mStageAdj->FUN_005e6e2c();
            }
            mAttackCollision->FUN_005ed648();
            if (!mSkipModel->unk10) {
                FUN_004ef230(mObjectAdj->getUnk48() + mStageAdj->getUnk30());
            }
        }
    } else {
        if (!isFlag(0x10)) {
            mAttackCollision->FUN_005ed648();
        }
        if (parent->unkCE8 == 1) {
            FUN_004ef230(parent->mObjectAdj->getUnk48() + parent->mStageAdj->getUnk30());
        }
    }
    mMotionSe->vf20();
    mStream->vf20();
    mCharaEffect->FUN_005c6928();
    unkCC8 = mVitality;
    mNetInterpMove->FUN_00506e9c();
    cNetSyncData* shared = unkD28.get();
    if (shared) {
        shared->FUN_004edc5c();
        if (shared->unk68 == 0.0f) {
            FUN_004ef72c();
        }
    }
}
#endif

// NON_MATCHING: the original also stores Unk00899554's vtable into the link at 0xca8 and uses other registers for
// the link's two parts. This is 126 words against 128, and 21 words off.
// The original's deleting destructor also calls operator delete, which is inlined into it here.
#ifdef NON_MATCHING
uCharaBase::~uCharaBase() {
}
#endif

void uCharaBase::vf88() {
    if (isFlag(8)) {
        FUN_004ef364();
    }
    mNetInterpMove->FUN_005069fc();
}

void uCharaBase::vf8C() {
    mStateManager->FUN_005181e8();
}

void uCharaBase::FUN_004ef9b4(s32 id) {
    mNetOriginalHostPlayerSerialID = id;
}

s32 uCharaBase::getNetOriginalHostPlayerSerialID() const {
    return mNetOriginalHostPlayerSerialID;
}

void uCharaBase::operator delete(void* p) {
    DTI.FUN_008048e0()->memFree(p);
}

} // namespace mercs
