#include "game/sMission.h"
#include "game/sEnemy.h"
#include "game/sSoundManager.h"

extern s32* DAT_008b5d58[]; // the numbers of the music of each stage, by the mission's group and place

extern template class MtSingleton<mercs::sMission>;
extern template class MtSingleton<mercs::sSoundManager>;

namespace mercs {

extern template class Unk00899720<sEnemy>;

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
