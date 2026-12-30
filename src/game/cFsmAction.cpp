// The base of the state machines' actions and their parameters.
#include "game/cFsmAction.h"
#include "engine/MtPropertyList.h"
#include "engine/sPad.h"
#include "engine/sResource.h"
#include "engine/sUnit.h"
#include "engine/uScheduler.h"
#include "game/cGameFlags.h"
#include "game/sMission.h"
#include "game/sNetworkManage.h"
#include "game/sRecord.h"
#include "game/uCharaBase.h"
#include "game/uEnemyBase.h"

extern template class MtSingleton<mercs::Unk008d5820>;
extern template class MtSingleton<mercs::sMission>;
extern template class MtSingleton<mercs::sRecord>;

namespace mercs {

cFsmAction::~cFsmAction() {
    if (mpScheduler) {
        mpScheduler->unk04_10 &= ~8;
        mpScheduler->vf3C();
        mpScheduler = 0;
    }
    releaseResource(unk18);
    mEventCollisionHitResult.clear();
}

void cFsmAction::vf18() {
    unk04 = false;
    unk05 = false;
    mArrangeEnd = false;
    mCheckCharaStateResult = false;
    mIsCharaSet = false;
    releaseResource(unk18);
    mFadeEnd = false;
    mRandomParam = 0;
    for (s32 i = 0; i < 5; i++) {
        mTimer[i] = 0.0f;
        unk90[i] = false;
    }
    unk0C = DAT_00817248;
    unk10 = DAT_00817248;
}

void cFsmAction::FUN_004a3070(bool value) {
    mFadeEnd = value;
}

void cFsmAction::FUN_004a3090(s32 value) {
}

void cFsmAction::FUN_004a3094(bool value) {
}

void cFsmAction::FUN_004a3878(s32 value) {
}

void cFsmAction::FUN_004a39d4(bool value) {
}

void cFsmAction::FUN_004a3a78(bool value) {
}

void cFsmAction::FUN_004a3b5c(u32 value) {
}

void cFsmAction::FUN_004a3b60(bool value) {
}

void cFsmAction::FUN_004a3c1c(f32 value) {
}

void cFsmAction::FUN_004a62b0(bool value, s32 index) {
    if (index >= 0 && mEventCollisionHitResult.mNum > index) {
        mEventCollisionHitResult[index] = value;
    }
}

void cFsmAction::FUN_004a6b4c(s32 num) {
    if (num >= 0) {
        MtSimpleArray<bool> result;
        result.mpData = new ((Unk00722300())) bool[num];
        result.mNum = num;
        mEventCollisionHitResult.swap(result);
    }
}

bool cFsmAction::FUN_006f2fa0() const {
    if (sNetworkManage::getInstance()->FUN_005e37fc() && sNetworkManage::getInstance()->FUN_005e35cc()) {
        return sMission::getInstance()->unk10E;
    }
    return true;
}

s32 cFsmAction::FUN_006f2f8c() const {
    return sUnit::mpInstance->FUN_00609790(10);
}

s32 cFsmAction::FUN_006f3048() const {
    return sPad::getInstance()->FUN_004d31f4(0);
}

#ifdef NON_MATCHING
// Not exact: the original converts mFrame before it calls FUN_0018a088; here the call comes first.
bool cFsmAction::FUN_006f305c() const {
    return mpScheduler && static_cast<u32>(mpScheduler->mFrame) >= mpScheduler->FUN_0018a088();
}
#endif

bool cFsmAction::FUN_006f30f4() const {
    return mpScheduler ? mpScheduler->mLoop : false;
}

bool cFsmAction::FUN_006f3158() const {
    return mpScheduler ? mpScheduler->mPause : false;
}

u32 cFsmAction::FUN_006f3168() const {
    return sRecord::getInstance()->mStageRecord.mKillCount.FUN_00712fac(uEnemyBase::DTI, 1);
}

#ifdef NON_MATCHING
// Not exact: where the inlined Unk008d5820::find compares the two IDs, they are loaded into each other's registers.
f32 cFsmAction::FUN_006f31dc() const {
    if (!sNetworkManage::getInstance()->FUN_005e35cc()) {
        cFlagsInterface* flags = Unk008d5820::getInstance()->find(cGameFlags<Mission>::DTI);
        if (flags->vf28(15)) {
            return 0.0f;
        }
    }
    return sMission::getInstance()->getTime();
}
#endif

bool cFsmAction::FUN_006f3928(s32 index) const {
    if (index < 0 || mEventCollisionHitResult.mNum <= index) {
        return false;
    }
    return mEventCollisionHitResult.mpData[index];
}

s32 cFsmAction::FUN_006f3ca0() const {
    return mEventCollisionHitResult.mNum;
}

bool cFsmAction::FUN_006f3dac() const {
    return mFadeEnd;
}

inline cFsmAction::cFsmCheckKillCountParameter::cParam::cParam()
    : mCountType(0), mDead(uCharaBase::DTI.mID), mKiller(uCharaBase::DTI.mID), mCount(0), mEqualFlag(0) {
}

MT_NEW_INSTANCE(cFsmAction)

MT_NEW_INSTANCE(cFsmAction::cFsmStartParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmEndParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmSetRandomParamParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmSetAreaJumpParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmSetGameFlagParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmStartPcsDemoParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmDrawMessageParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmDeleteMessageParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmLockPlayerParameter)

MT_NEW_INSTANCE(cFsmAction::cCharaSetParam)

MT_NEW_INSTANCE(cFsmAction::cEnemyCountCheckParam)

MT_NEW_INSTANCE(cFsmAction::cCheckCharaStateParam)

MT_NEW_INSTANCE(cFsmAction::cLimitEnemyCountParam)

MT_NEW_INSTANCE(cFsmAction::cCheckCharaSetParam)

MT_NEW_INSTANCE(cFsmAction::cFsmNewSchedulerParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmKillSchedulerParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmResumeSchedulerParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmPauseSchedulerParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmSetLoopSchedulerParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmSetFrameSchedulerParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmFadeInParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmFadeOutParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmCheckFadeEndParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmCheckKillCountParameter)

MT_NEW_INSTANCE(cFsmAction::cArgCountCharaParameter)

MT_NEW_INSTANCE(cFsmAction::cTimerParameter)

MT_NEW_INSTANCE(cFsmAction::cRequestTutorialVoiceParameter)

MT_NEW_INSTANCE(cFsmAction::cFsmCheckKillCountParameter::cParam)

void cFsmAction::cFsmStartParameter::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
}

void cFsmAction::cFsmEndParameter::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
}

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cCharaSetParam::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mArrangeList", mArrangeList));
}
#endif

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "FSM", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mArrangeEnd", &mArrangeEnd));
    list->FUN_002234b8(MtProperty(this, "mCheckCharaStateResult", &mCheckCharaStateResult));
    list->FUN_002234b8(MtProperty(this, "mIsCharaSet", &mIsCharaSet));
    list->FUN_002234b8(MtProperty(this, "mEventCollisionHitResult", MtProperty::TYPE_BOOL, &cFsmAction::FUN_006f3928,
                                  &cFsmAction::FUN_004a62b0, 0, &cFsmAction::FUN_006f3ca0, &cFsmAction::FUN_004a6b4c));
    list->FUN_002234b8(MtProperty(this, "mEnemyKillCount", MtProperty::TYPE_U32, &cFsmAction::FUN_006f3168,
                                  &cFsmAction::FUN_004a3b5c));
    list->FUN_002234b8(
        MtProperty(this, "mEnemyCount", MtProperty::TYPE_S32, &cFsmAction::FUN_006f2f8c, &cFsmAction::FUN_004a3090));
    list->FUN_002234b8(MtProperty(this, "mIsFsmSchedulerLoop", MtProperty::TYPE_BOOL, &cFsmAction::FUN_006f30f4,
                                  &cFsmAction::FUN_004a3a78));
    list->FUN_002234b8(MtProperty(this, "mIsFsmSchedulerPause", MtProperty::TYPE_BOOL, &cFsmAction::FUN_006f3158,
                                  &cFsmAction::FUN_004a3b60));
    list->FUN_002234b8(MtProperty(this, "mIsFsmSchedulerEnd", MtProperty::TYPE_BOOL, &cFsmAction::FUN_006f305c,
                                  &cFsmAction::FUN_004a39d4));
    list->FUN_002234b8(
        MtProperty(this, "mFadeEnd", MtProperty::TYPE_BOOL, &cFsmAction::FUN_006f3dac, &cFsmAction::FUN_004a3070));
    list->FUN_002234b8(MtProperty(this, "mMissionLimitSec", MtProperty::TYPE_F32, &cFsmAction::FUN_006f31dc,
                                  &cFsmAction::FUN_004a3c1c));
    list->FUN_002234b8(MtProperty(this, "mIsKillCountEnd", &mIsKillCountEnd));
    list->FUN_002234b8(MtProperty(this, "mCharaCount", mCharaCount, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(
        MtProperty(this, "mControlType", MtProperty::TYPE_S32, &cFsmAction::FUN_006f3048, &cFsmAction::FUN_004a3878));
    list->FUN_002234b8(MtProperty(this, "mRandomParam", &mRandomParam, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTimer", mTimer, MtProperty::ATTR_ARRAY, 5));
    list->FUN_002234b8(
        MtProperty(this, "mNetSyncEnd", MtProperty::TYPE_BOOL, &cFsmAction::FUN_006f2fa0, &cFsmAction::FUN_004a3094));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

void cFsmAction::cTimerParameter::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mTimerNo", &mTimerNo));
    list->FUN_002234b8(MtProperty(this, "mStatus", reinterpret_cast<s32*>(&mStatus)));
}

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cCheckCharaSetParam::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mCondition", &mCondition));
    list->FUN_002234b8(MtProperty(this, "mArrangeList", mArrangeList));
}
#endif

void cFsmAction::cFsmFadeInParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mSecond", &mSecond));
}

void cFsmAction::cFsmFadeOutParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mSecond", &mSecond));
}

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cCheckCharaStateParam::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mCheckState", &mCheckState));
    list->FUN_002234b8(MtProperty(this, "mCondition", &mCondition));
    list->FUN_002234b8(MtProperty(this, "mArrangeList", mArrangeList));
}
#endif

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cEnemyCountCheckParam::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mKeepCount", &mKeepCount));
    list->FUN_002234b8(MtProperty(this, "mIsRandom", &mIsRandom));
    list->FUN_002234b8(MtProperty(this, "mRandomRadius", &mRandomRadius));
    list->FUN_002234b8(MtProperty(this, "mIsNearArrange", &mIsNearArrange));
    list->FUN_002234b8(MtProperty(this, "mArrangeTimerMin", &mArrangeTimerMin));
    list->FUN_002234b8(MtProperty(this, "mArrangeTimerMax", &mArrangeTimerMax));
    list->FUN_002234b8(MtProperty(this, "mArrangeList", mArrangeList));
}
#endif

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cLimitEnemyCountParam::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mLimitCount", &mLimitCount));
    list->FUN_002234b8(MtProperty(this, "mArrangeCount", &mArrangeCount));
    list->FUN_002234b8(MtProperty(this, "mIsRandom", &mIsRandom));
    list->FUN_002234b8(MtProperty(this, "mRandomRadius", &mRandomRadius));
    list->FUN_002234b8(MtProperty(this, "mIsNearArrange", &mIsNearArrange));
    list->FUN_002234b8(MtProperty(this, "mArrangeTimerMin", &mArrangeTimerMin));
    list->FUN_002234b8(MtProperty(this, "mArrangeTimerMax", &mArrangeTimerMax));
    list->FUN_002234b8(MtProperty(this, "mArrangeList", mArrangeList));
}
#endif

void cFsmAction::cArgCountCharaParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mIndex", &mIndex));
    list->FUN_002234b8(MtProperty(this, "mIdType", &mIdType));
    list->FUN_002234b8(MtProperty(this, "mId", &mId));
}

void cFsmAction::cFsmLockPlayerParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mIsLock", reinterpret_cast<s32*>(&mIsLock)));
    cAICopiableParameter::vf10(list);
}

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cFsmDrawMessageParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDrawArea", reinterpret_cast<s32*>(&mDrawArea)));
    list->FUN_002234b8(MtProperty(this, "mDrawPosition", &mDrawPosition));
    list->FUN_002234b8(MtProperty(this, "mMessageType", reinterpret_cast<s32*>(&mMessageType)));
    list->FUN_002234b8(MtProperty(this, "mMessageNum", &mMessageNum));
    cAICopiableParameter::vf10(list);
}
#endif

void cFsmAction::cFsmSetAreaJumpParameter::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mArea", &mArea));
}

void cFsmAction::cFsmSetGameFlagParameter::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mType", &mType));
    list->FUN_002234b8(MtProperty(this, "mFlagNo", &mFlagNo));
    list->FUN_002234b8(MtProperty(this, "mIsSet", reinterpret_cast<s32*>(&mIsSet)));
}

cResource* cFsmAction::cFsmStartPcsDemoParameter::FUN_004a5ce8() {
    return mpFsmResource;
}

void cFsmAction::cFsmStartPcsDemoParameter::FUN_004a5cf0(cResource* resource) {
    setResource(mpFsmResource, resource);
}

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cFsmStartPcsDemoParameter::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "FsmResource", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&cFsmStartPcsDemoParameter::FUN_004a5ce8),
                                  reinterpret_cast<MtProperty::SetResource>(&cFsmStartPcsDemoParameter::FUN_004a5cf0)));
}
#endif

cResource* cFsmAction::cFsmNewSchedulerParameter::FUN_004a5a48() {
    return mpResScheduler;
}

void cFsmAction::cFsmNewSchedulerParameter::FUN_004a5a50(cResource* resource) {
    releaseResource(mpResScheduler);
    if (resource) {
        if (resource->mAttr & 8) {
            mpResScheduler = FUN_006a3634(sResource::mpInstance, resource, 1);
        } else {
            mpResScheduler = resource;
            mpResScheduler->FUN_00697924();
        }
    }
}

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cFsmNewSchedulerParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mMoveLine", &mMoveLine));
    list->FUN_002234b8(MtProperty(this, "mpResScheduler", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&cFsmNewSchedulerParameter::FUN_004a5a48),
                                  reinterpret_cast<MtProperty::SetResource>(&cFsmNewSchedulerParameter::FUN_004a5a50)));
    list->FUN_002234b8(MtProperty(this, "mbPause", &mbPause));
    list->FUN_002234b8(MtProperty(this, "mbLoop", &mbLoop));
}
#endif

void cFsmAction::cFsmDeleteMessageParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDrawArea", reinterpret_cast<s32*>(&mDrawArea)));
    cAICopiableParameter::vf10(list);
}

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cFsmCheckKillCountParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mArray", mArray));
}
#endif

void cFsmAction::cFsmCheckKillCountParameter::cParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mCountType", &mCountType));
    list->FUN_002234b8(MtProperty(this, "mDead", &mDead));
    list->FUN_002234b8(MtProperty(this, "mKiller", &mKiller));
    list->FUN_002234b8(MtProperty(this, "mCount", &mCount));
    list->FUN_002234b8(MtProperty(this, "mEqualFlag", &mEqualFlag));
}

void cFsmAction::cFsmSetRandomParamParameter::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mMax", &mMax));
}

#ifdef NON_MATCHING
// The offsets into the file's constant table are four less than the original's, which starts with four zero bytes
// that no function reads.
void cFsmAction::cEventCollisionHitCheckParam::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mCollisionList", mCollisionList));
}
#endif

void cFsmAction::cFsmSetLoopSchedulerParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mbLoop", &mbLoop));
}

void cFsmAction::cFsmSetFrameSchedulerParameter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mFrame", &mFrame));
}

void cFsmAction::cRequestTutorialVoiceParameter::vf10(MtPropertyList* list) {
    cAICopiableParameter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mReqNo", &mReqNo));
}

} // namespace mercs
