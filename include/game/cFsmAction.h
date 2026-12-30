#ifndef GAME_C_FSM_ACTION_H
#define GAME_C_FSM_ACTION_H

#include <string.h>

#include "engine/MtArray.h"
#include "engine/MtSimpleArray.h"
#include "engine/MtVector.h"
#include "engine/cAIObject.h"
#include "engine/cResource.h"
#include "game/cArrangeListParam.h"
#include "game/cCollisionListParam.h"
#include "game/cEventCollision.h"

class uScheduler;

extern const u32 DAT_00817248; // all bits set

namespace mercs {

// The base of what a state machine drives: the actions any machine of the game can ask for. The names of the members
// that no property gives are ours.
class cFsmAction : public MtObject {
    MT_CLASS(cFsmAction)

    // What the actions take from a state machine.
    class cFsmStartParameter : public cAICopiableParameter {
        MT_CLASS(cFsmStartParameter)

        virtual void vf10(MtPropertyList* list);
    };

    class cFsmEndParameter : public cAICopiableParameter {
        MT_CLASS(cFsmEndParameter)

        virtual void vf10(MtPropertyList* list);
    };

    class cFsmSetRandomParamParameter : public cAICopiableParameter {
        MT_CLASS(cFsmSetRandomParamParameter)

        cFsmSetRandomParamParameter() : mMax(2) {
        }
        virtual void vf10(MtPropertyList* list);

        u32 mMax;
    };

    class cFsmSetAreaJumpParameter : public cAICopiableParameter {
        MT_CLASS(cFsmSetAreaJumpParameter)

        cFsmSetAreaJumpParameter() : mArea(0) {
        }
        virtual void vf10(MtPropertyList* list);

        u32 mArea;
    };

    class cFsmSetGameFlagParameter : public cAICopiableParameter {
        MT_CLASS(cFsmSetGameFlagParameter)

        cFsmSetGameFlagParameter() : mType(0), mFlagNo(0), mIsSet(true) {
        }
        virtual void vf10(MtPropertyList* list);

        u32 mType;
        u32 mFlagNo;
        bool mIsSet;
    };

    class cFsmStartPcsDemoParameter : public cAICopiableParameter {
        MT_CLASS(cFsmStartPcsDemoParameter)

        cFsmStartPcsDemoParameter() : mpFsmResource(0) {
        }
        virtual ~cFsmStartPcsDemoParameter() {
            releaseResource(mpFsmResource);
        }
        virtual void vf10(MtPropertyList* list);

        // The accessors of "FsmResource"; the member's name is ours.
        cResource* FUN_004a5ce8();
        void FUN_004a5cf0(cResource* resource);

        cResource* mpFsmResource;
    };

    class cFsmDrawMessageParameter : public cAICopiableParameter {
        MT_CLASS(cFsmDrawMessageParameter)

        cFsmDrawMessageParameter() : mDrawArea(0), mDrawPosition(0.0f, 0.0f), mMessageType(0), mMessageNum(0) {
        }
        virtual void vf10(MtPropertyList* list);

        u8 mDrawArea;
        MtVector2 mDrawPosition;
        u8 mMessageType;
        u32 mMessageNum;
    };

    class cFsmDeleteMessageParameter : public cAICopiableParameter {
        MT_CLASS(cFsmDeleteMessageParameter)

        cFsmDeleteMessageParameter() : mDrawArea(0) {
        }
        virtual void vf10(MtPropertyList* list);

        u8 mDrawArea;
    };

    class cFsmLockPlayerParameter : public cAICopiableParameter {
        MT_CLASS(cFsmLockPlayerParameter)

        cFsmLockPlayerParameter() : mIsLock(false) {
        }
        virtual void vf10(MtPropertyList* list);

        bool mIsLock;
    };

    class cCharaSetParam : public cAICopiableParameter {
        MT_CLASS(cCharaSetParam)

        virtual void vf10(MtPropertyList* list);

        cArrangeListParam mArrangeList;
    };

    // The names of the members that no property gives are ours.
    class cEnemyCountCheckParam : public cAICopiableParameter {
        MT_CLASS(cEnemyCountCheckParam)

        cEnemyCountCheckParam() {
            mKeepCount = 6;
            mIsRandom = false;
            mRandomRadius = 0.0f;
            mIsNearArrange = true;
            mArrangeTimerMin = 0.0f;
            mArrangeTimerMax = 0.0f;
            unk3C = 0.0f;
            unk40 = 0.0f;
        }
        virtual void vf10(MtPropertyList* list);

        u32 mKeepCount;
        bool mIsRandom;
        f32 mRandomRadius;
        bool mIsNearArrange;
        f32 mArrangeTimerMin;
        f32 mArrangeTimerMax;
        cArrangeListParam mArrangeList;
        f32 unk3C;
        f32 unk40;
        MtSimpleArray<s32> unk44;
    };

    class cCheckCharaStateParam : public cAICopiableParameter {
        MT_CLASS(cCheckCharaStateParam)

        cCheckCharaStateParam() {
            mCheckState = 0;
            mCondition = 0;
        }
        virtual void vf10(MtPropertyList* list);

        s32 mCheckState;
        s32 mCondition;
        cArrangeListParam mArrangeList;
    };

    // The names of the members that no property gives are ours.
    class cLimitEnemyCountParam : public cAICopiableParameter {
        MT_CLASS(cLimitEnemyCountParam)

        cLimitEnemyCountParam() {
            mLimitCount = 1;
            mArrangeCount = 1;
            unk0C = 1;
            mIsRandom = false;
            mRandomRadius = 0.0f;
            mIsNearArrange = true;
            mArrangeTimerMin = 0.0f;
            mArrangeTimerMax = 0.0f;
            unk44 = 0.0f;
            unk48 = 0.0f;
        }
        virtual void vf10(MtPropertyList* list);

        u32 mLimitCount;
        u32 mArrangeCount;
        u32 unk0C;
        bool mIsRandom;
        f32 mRandomRadius;
        bool mIsNearArrange;
        f32 mArrangeTimerMin;
        f32 mArrangeTimerMax;
        cArrangeListParam mArrangeList;
        f32 unk44;
        f32 unk48;
        MtSimpleArray<s32> unk4C;
    };

    class cCheckCharaSetParam : public cAICopiableParameter {
        MT_CLASS(cCheckCharaSetParam)

        cCheckCharaSetParam() {
            mCondition = 0;
        }
        virtual void vf10(MtPropertyList* list);

        s32 mCondition;
        cArrangeListParam mArrangeList;
    };

    class cEventCollisionHitCheckParam : public cAICopiableParameter {
        MT_CLASS(cEventCollisionHitCheckParam)

        virtual void vf10(MtPropertyList* list);

        cCollisionListParam mCollisionList;
    };

    class cFsmNewSchedulerParameter : public cAICopiableParameter {
        MT_CLASS(cFsmNewSchedulerParameter)

        cFsmNewSchedulerParameter() : mMoveLine(0), mpResScheduler(0), mbPause(false), mbLoop(false) {
        }
        virtual ~cFsmNewSchedulerParameter() {
            releaseResource(mpResScheduler);
        }
        virtual void vf10(MtPropertyList* list);

        // The accessors of "mpResScheduler".
        cResource* FUN_004a5a48();
        void FUN_004a5a50(cResource* resource);

        s32 mMoveLine;
        cResource* mpResScheduler;
        bool mbPause;
        bool mbLoop;
    };

    class cFsmKillSchedulerParameter : public cAICopiableParameter {
        MT_CLASS(cFsmKillSchedulerParameter)
    };

    class cFsmResumeSchedulerParameter : public cAICopiableParameter {
        MT_CLASS(cFsmResumeSchedulerParameter)
    };

    class cFsmPauseSchedulerParameter : public cAICopiableParameter {
        MT_CLASS(cFsmPauseSchedulerParameter)
    };

    class cFsmSetLoopSchedulerParameter : public cAICopiableParameter {
        MT_CLASS(cFsmSetLoopSchedulerParameter)

        cFsmSetLoopSchedulerParameter() : mbLoop(true) {
        }
        virtual void vf10(MtPropertyList* list);

        bool mbLoop;
    };

    class cFsmSetFrameSchedulerParameter : public cAICopiableParameter {
        MT_CLASS(cFsmSetFrameSchedulerParameter)

        cFsmSetFrameSchedulerParameter() : mFrame(0) {
        }
        virtual void vf10(MtPropertyList* list);

        u32 mFrame;
    };

    class cFsmFadeInParameter : public cAICopiableParameter {
        MT_CLASS(cFsmFadeInParameter)

        cFsmFadeInParameter() : mSecond(0.0f) {
        }
        virtual void vf10(MtPropertyList* list);

        f32 mSecond;
    };

    class cFsmFadeOutParameter : public cAICopiableParameter {
        MT_CLASS(cFsmFadeOutParameter)

        cFsmFadeOutParameter() : mSecond(0.0f) {
        }
        virtual void vf10(MtPropertyList* list);

        f32 mSecond;
    };

    class cFsmCheckFadeEndParameter : public cAICopiableParameter {
        MT_CLASS(cFsmCheckFadeEndParameter)
    };

    class cFsmCheckKillCountParameter : public cAICopiableParameter {
        MT_CLASS(cFsmCheckKillCountParameter)

        // One count of kills to compare with.
        class cParam : public MtObject {
            MT_CLASS(cParam)

            cParam();
            virtual void vf10(MtPropertyList* list);

            s32 mCountType;
            u32 mDead;   // the ID of a class
            u32 mKiller; // the same
            u32 mCount;
            u32 mEqualFlag;
        };

        cFsmCheckKillCountParameter() : mArray(false) {
        }
        virtual ~cFsmCheckKillCountParameter() {
            mArray.deleteAll();
        }
        virtual void vf10(MtPropertyList* list);

        MtArray mArray;
    };

    // The name of unk10 is ours.
    class cArgCountCharaParameter : public cAICopiableParameter {
        MT_CLASS(cArgCountCharaParameter)

        cArgCountCharaParameter() : mIndex(0), mIdType(2), mId(0), unk10(0) {
        }
        virtual void vf10(MtPropertyList* list);

        s32 mIndex;
        s32 mIdType;
        u32 mId;
        u32 unk10;
    };

    class cTimerParameter : public cAICopiableParameter {
        MT_CLASS(cTimerParameter)

        cTimerParameter() : mTimerNo(0), mStatus(0) {
        }
        virtual void vf10(MtPropertyList* list);

        u32 mTimerNo;
        u8 mStatus;
    };

    class cRequestTutorialVoiceParameter : public cAICopiableParameter {
        MT_CLASS(cRequestTutorialVoiceParameter)

        cRequestTutorialVoiceParameter() : mReqNo(0) {
        }
        virtual void vf10(MtPropertyList* list);

        u32 mReqNo;
    };

    cFsmAction()
        : unk04(false), unk05(false), unk08(0), unk0C(DAT_00817248), unk10(DAT_00817248), mArrangeEnd(false),
          mCheckCharaStateResult(false), mIsCharaSet(false), unk18(0), unk4C(0), mpScheduler(0), mFadeEnd(false),
          mIsKillCountEnd(false), mRandomParam(0) {
        memset(mCharaCount, 0, sizeof(mCharaCount));
        for (s32 i = 0; i < 5; i++) {
            mTimer[i] = 0.0f;
            unk90[i] = false;
        }
    }
    virtual ~cFsmAction();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // clears everything

    // The accessors of the properties.
    bool FUN_006f3928(s32 index) const; // "mEventCollisionHitResult"
    void FUN_004a62b0(bool value, s32 index);
    s32 FUN_006f3ca0() const;
    void FUN_004a6b4c(s32 num);
    u32 FUN_006f3168() const; // "mEnemyKillCount"
    void FUN_004a3b5c(u32 value);
    s32 FUN_006f2f8c() const; // "mEnemyCount"
    void FUN_004a3090(s32 value);
    bool FUN_006f30f4() const; // "mIsFsmSchedulerLoop"
    void FUN_004a3a78(bool value);
    bool FUN_006f3158() const; // "mIsFsmSchedulerPause"
    void FUN_004a3b60(bool value);
    bool FUN_006f305c() const; // "mIsFsmSchedulerEnd"
    void FUN_004a39d4(bool value);
    bool FUN_006f3dac() const; // "mFadeEnd"
    void FUN_004a3070(bool value);
    f32 FUN_006f31dc() const; // "mMissionLimitSec"
    void FUN_004a3c1c(f32 value);
    s32 FUN_006f3048() const; // "mControlType"
    void FUN_004a3878(s32 value);
    bool FUN_006f2fa0() const; // "mNetSyncEnd"
    void FUN_004a3094(bool value);

    bool unk04;
    bool unk05;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    bool mArrangeEnd;
    bool mCheckCharaStateResult;
    bool mIsCharaSet;
    cResource* unk18;
    MtSimpleArray<bool> mEventCollisionHitResult;
    cEventCollision unk24;
    u32 unk4C;
    uScheduler* mpScheduler; // the name is ours
    bool mFadeEnd;
    bool mIsKillCountEnd;
    u32 mCharaCount[8];
    u32 mRandomParam;
    f32 mTimer[5];
    bool unk90[5];
};

} // namespace mercs

#endif
