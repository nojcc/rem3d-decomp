#include "game/sMission.h"
#include "engine/MtMath.h"
#include "engine/cAIFSM.h"
#include "engine/sLtSound.h"
#include "engine/sMain.h"
#include "engine/sUnit.h"
#include "game/cFsmAction.h"
#include "game/cGameFlags.h"
#include "game/sAchievement.h"
#include "game/sEnemy.h"
#include "game/sGameConfig.h"
#include "game/sNetworkManage.h"
#include "game/sSoundManager.h"
#include "game/uPlayer.h"

#include <float.h>

extern s32* DAT_008b5d58[]; // the numbers of the music of each stage, by the mission's group and place
extern s8* DAT_008b5d70[];  // by group and place, whether the last seconds have a music of their own; or 0

extern template class MtSingleton<mercs::sAchievement>;
extern template class MtSingleton<mercs::sGameConfig>;
extern template class MtSingleton<mercs::sMission>;
extern template class MtSingleton<mercs::sSoundManager>;
extern template class MtSingleton<mercs::Unk008d5820>;

namespace mercs {

extern template class Unk00899720<sEnemy>;
extern template class cGameFlags<Common>;
extern template class cGameFlags<System>;

void sMission::FUN_005de9c8(cResource* mission) {
    setHeldResource(unk54, mission);
    if (unk54.mp) {
        for (u32 i = 0; i < 5; i++) {
            unk2C[i] = unk54.mp->mClearScoreSolo[i];
        }
        for (u32 i = 0; i < 5; i++) {
            unk40[i] = unk54.mp->mClearScoreDuo[i];
        }
        unkB8 = unk54.mp->unk98;
    }
}

void sMission::FUN_005dea60() {
    sSoundManager* sound = sSoundManager::getInstance();
    if (sound->FUN_00711744() != 81) {
        sound->FUN_005abd30(81);
        unk78 = 81;
    }
}

void sMission::FUN_005dea9c() {
    if (unk78 != -1 && unk78 != mStageBgmNo) {
        sSoundManager::getInstance()->FUN_005abe28(this);
    }
    sSoundManager::getInstance()->FUN_005ab7fc(7);
}

#ifdef NON_MATCHING
// The original reads the number of starts into one register and copies it to the one that keeps it, one instruction
// more than here.
u32 sMission::FUN_005deadc(u32 mark) {
    if (unk5C.mp) {
        u32 num = unk5C.mp->mPointArray.mLength;
        if (num) {
            for (u32 i = 0; i < 5; i++) {
                u32 no = 0;
                if (num > 1) {
                    no = FUN_005e4ae8(num - 1);
                }
                rStartPosition::PointData* point = unk5C.mp->FUN_005d9ce4(no);
                if (!point->unk30) {
                    if (mark) {
                        point->unk30 = true;
                    }
                    return no;
                }
            }
            for (u32 i = 0; i < num; i++) {
                rStartPosition::PointData* point = unk5C.mp->FUN_005d9ce4(i);
                if (!point->unk30) {
                    if (mark) {
                        point->unk30 = true;
                    }
                    return i;
                }
            }
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// The original frees the first holder's resource after a branch and the second's without one; here it is the other
// way round, which makes the function one instruction shorter.
void sMission::vf18() {
    mCharaID[0] = 0x80010000;
    mCharaID[1] = 0x80000000;
    memset(mWeaponSetNo, 0, sizeof(mWeaponSetNo));
    mElaps = 0.0f;
    mLimitSec = 0.0f;
    unk6C = 0.0f;
    unk70 = 0.0f;
    mStageBgmNo = -1;
    unk78 = -1;
    mComboScore = unk84 = mComboCount = unk8C = unk90 = 0;
    mComboSec = unk98 = 0.0f;
    mComboBonusSec = unkA0 = 0.0f;
    unkA4 = unkA8 = 0;
    unkAC = unkB0 = 0;
    unkB4 = false;
    unkB5 = false;
    unkBC = false;
    FUN_005dd864();
    setHeldResource(unk54, 0);
    setHeldResource(unk5C, 0);
    mStpIndex[0] = 0;
    mStpIndex[1] = 0;
    unk10F = 0;
    unk110 = 0.0f;
    unk114 = 0;
    unk118 = 0.0f;
    unk11C = 0;
    unk128 = 0;
    unk124 = 0;
    unkF4 = false;
    unk101 = false;
    unk103 = false;
    unkF5 = false;
    unk102 = false;
    unk104 = false;
    if (!unkF0.get()) {
        unkF0.reset(new (16) cNetSyncData);
    }
    unkF8 = 0.0f;
    unk10E = false;
}
#endif

#ifdef NON_MATCHING
// The original copies the null resource to a second register for the first holder; 4 of 18 words differ.
void sMission::FUN_005df3e4() {
    FUN_005dd864();
    setHeldResource(unk54, 0);
    setHeldResource(unk5C, 0);
}
#endif

#ifdef NON_MATCHING
// Makes an object of the class of that name, or nothing if it is not a T. The name is ours.
template <class T> static inline T* createObject(const char* name) {
    MtObject* object = FUN_008092d8(name, &DAT_008e5258)->newInstance();
    if (!object || !isA<T>(object)) {
        return 0;
    }
    return static_cast<T*>(object);
}

// Only the choice of registers differs, in the class test and in the growing of the two arrays.
void sMission::FUN_005df42c(rAIFSM* fsm) {
    if (!fsm) {
        return;
    }
    cFsmAction* action = createObject<cFsmAction>(fsm->mOwnerObjectName.c_str());
    if (action) {
        unkD4.push(action);
        cAIFSM* machine = new (16) cAIFSM;
        if (machine) {
            mFsm.push(machine);
            machine->FUN_00613514(action, fsm, 0, 0);
        }
    }
}
#endif

#ifdef NON_MATCHING
// The registers differ, and the original stores cRemoteCall's vtable into the call when it goes out of
// scope, as if cRemoteCall's destructor had a body.
void sMission::vf1C() {
    if (!Unk008d5820::getInstance()->find<System>()->vf28(1)) {
        return;
    }
    FUN_005dc61c();
    cFlagsInterface* mission = Unk008d5820::getInstance()->FUN_007f5c18();
    if (!mission->vf28(13) && !mission->vf28(0)) {
        return;
    }
    sMain* main = sMain::getInstance();
    f32 time = main->mDeltaTime / main->getFps();
    mElaps += time;
    unk6C = mLimitSec;
    unkB4 = false;
    unkB5 = false;
    cFlagsInterface* common = Unk008d5820::getInstance()->find<Common>();
    mission = Unk008d5820::getInstance()->FUN_007f5c18();
    if (!mission->vf28(1) && !common->vf28(1) && !sMain::getInstance()->isPaused() && !mission->vf28(0)) {
        bool busy = false;
        for (s32 i = 0; i < sNetworkManage::getInstance()->unk1D8; i++) {
            uPlayer* player = sNetworkManage::getInstance()->FUN_005e3894(i);
            if (player && player->isUnkCB0()) {
                busy = true;
            }
        }
        if (!busy) {
            mLimitSec -= time;
            if (mLimitSec < 0.0f) {
                if (sNetworkManage::getInstance()->FUN_005e35cc()) {
                    mLimitSec = 0.0f;
                } else {
                    mLimitSec = FLT_EPSILON;
                }
            }
        }
    }
    if (sNetworkManage::getInstance()->FUN_005e35cc()) {
        bool ended = mission->vf28(0);
        if (ended) {
            mComboSec = 0.0f;
        }
        if (ended || (!mission->vf28(1) && !common->vf28(1) && !sMain::getInstance()->isPaused())) {
            mComboSec -= time;
            if (mComboSec < 0.0f) {
                unk90 = MtMax(mComboCount, unk90);
                if (mComboCount && mLimitSec != 0.0f && !mission->vf28(0)) {
                    sAchievement::getInstance()->unk19 = 0;
                }
                mComboSec = 0.0f;
                mComboCount = 0;
                unk8C = 0;
            }
            if (unk98 > 0.0f || mission->vf28(0)) {
                unk84 = mComboScore;
                mComboScore = 0;
                FUN_005df7b4(unk84);
            }
            mComboBonusSec -= time;
            if (mComboBonusSec <= 0.0f) {
                mComboBonusSec = 0.0f;
                unkA8 = unkA4;
                unkA4 = 0;
                unkAC = 0;
                unkB0 = 0;
            }
        }
    }
    if (sNetworkManage::getInstance()->FUN_005e35cc()) {
        bool send = false;
        unkF8 += sMain::getInstance()->mDeltaTime;
        u32 size = 4;
        if (unkF8 >= 30.0f) {
            unkF8 = 0.0f;
            send = true;
        }
        if (sMission::getInstance()->unkB4 || sMission::getInstance()->unkB5 || mission->vf28(0)) {
            size = 16;
            send = true;
        }
        if (send) {
            cNetSyncData* data = unkF0.get();
            if (data && sNetworkManage::getInstance()->FUN_005e37fc()) {
                cNetSyncData::cLimitSecSyncData call;
                call.unk08 = sMission::getInstance()->mLimitSec;
                call.unk0C = sMission::getInstance()->mComboSec;
                call.unk10 = sMission::getInstance()->mComboBonusSec;
                data->FUN_0025e3c0(data->unk2C, call, size);
            }
        }
    }
    if (Unk008d5820::getInstance()->FUN_007f5c18()->vf28(0) && !sAchievement::getInstance()->unk24) {
        sAchievement::getInstance()->unk24 = 1;
        bool none = true;
        u32 num = sUnit::mpInstance->FUN_00609790(10);
        cUnit* unit = sUnit::mpInstance->mMoveLine[10].mpTop;
        for (u32 i = 0; i < num; i++) {
            if (unit && static_cast<uCharaBase*>(unit)->mVitality > 0.0f) {
                none = false;
                break;
            }
            unit = unit->mpNext;
        }
        sAchievement::getInstance()->unk25 = none;
    }
    for (u32 i = 0; i < mFsm.mLength; i++) {
        static_cast<cAIFSM*>(mFsm.mpArray[i])->vf20();
    }
}
#endif

void sMission::FUN_005df694() {
    sSoundManager* sound = sSoundManager::getInstance();
    if (mStageBgmNo != -1 && unk78 != 81) {
        if (mLimitSec <= 30.0f) {
            s32 group = FUN_005d9ccc(mMissionID);
            s32 change = 1;
            if (DAT_008b5d70[group]) {
                change = DAT_008b5d70[group][FUN_005d9cd8(mMissionID)];
            }
            if (change) {
                if (unk78 != 80) {
                    sound->FUN_005abd30(80);
                    unk78 = 80;
                }
            }
        } else if (unk78 != mStageBgmNo) {
            if (unk78 == 80) {
                sound->FUN_005ab7fc(11);
                unk78 = mStageBgmNo;
            } else {
                sLtSound::mpInstance->FUN_006893a4(sGameConfig::getInstance()->unk28 * 0.05f, false);
                sound->FUN_005abd94(mStageBgmNo, this, 0);
                unk78 = mStageBgmNo;
            }
        }
    }
}

void sMission::FUN_005df7b4(s32 score) {
    if (static_cast<s32>(9999999 - mScore) < score) {
        mScore = 9999999;
    } else {
        mScore += score;
    }
}

void sMission::FUN_005df7d8() {
    mElaps = 0.0f;
    mLimitSec = 0.0f;
    if (unk54.mp) {
        mLimitSec = unk54.mp->unk64;
    }
    unk6C = mLimitSec;
    unk78 = -1;
    s32 group = FUN_005d9ccc(mMissionID);
    s32 no = FUN_005d9cd8(mMissionID);
    if (group == -1 || no == -1) {
        mStageBgmNo = 0;
    } else {
        mStageBgmNo = DAT_008b5d58[group][no];
    }
    if (unk54.mp) {
        sEnemy::getInstance()->mThinkCharaMax = unk54.mp->unkC8;
    }
    mScore = 0;
    mComboScore = unk84 = mComboCount = unk8C = unk90 = 0;
    mComboSec = unk98 = 0.0f;
    mComboBonusSec = unkA0 = 0.0f;
    unkBC = false;
    unk10F = 0;
    unk110 = 0.0f;
    unk114 = 0;
    unk118 = 0.0f;
    unk11C = 0;
}

#ifdef NON_MATCHING
// The original writes the two holders through a pointer that moves along them, and the lists through the object;
// 13 of 39 words differ.
sMission::sMission() : mFsm(false), unkD4(false) {
    mMissionID = 0;
    vf18();
}
#endif

#ifdef NON_MATCHING
// The original sets up the 1 that the lists' destructors store earlier and keeps their vtable in a register.
sMission::~sMission() {
    FUN_005dd864();
    if (unkF0.get()) {
        unkF0->FUN_0025ebe8();
        unkF0.reset();
    }
}
#endif

} // namespace mercs
