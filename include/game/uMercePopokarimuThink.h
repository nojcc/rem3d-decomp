#ifndef GAME_U_MERCE_POPOKARIMU_THINK_H
#define GAME_U_MERCE_POPOKARIMU_THINK_H

#include "engine/MtVector.h"
#include "game/uMercePopokarimu.h"
#include "game/uMerceThink.h"

namespace mercs {

extern const s32 DAT_0081495c[]; // probably how often it turns behind itself, by level
extern f32 DAT_008ac874[];       // probably the time between those turns, by level
extern const f32 DAT_00814988[]; // probably how long it stays down, by level
extern f32 DAT_008ac680;         // probably how near it slashes
extern f32 DAT_008ac690;         // probably how near it stamps
extern f32 DAT_008ac694;         // probably three more ranges of attacks
extern f32 DAT_008ac698;
extern f32 DAT_008ac6a0; // probably how near it pounces
extern u32 DAT_008ac6a8; // probably a chance in percent, as is the next
extern u32 DAT_008ac6b4;
extern f32 DAT_008ac6c0; // probably the time between take-off checks
extern f32 DAT_008ac6cc; // probably the time between landing checks

// The member names that are words are our translations of the property labels.
class uMercePopokarimuThink : public uMerceThink {
    MT_CLASS(uMercePopokarimuThink)

    uMercePopokarimuThink() : unk68(0), unk94(false) {
        init();
    }
    uMercePopokarimuThink(uCharaBase* chara);
    virtual ~uMercePopokarimuThink();
    virtual void vf10(MtPropertyList* list);
    virtual void vf4C(u32 no, u32 arg, const void* param);
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf68();
    virtual u32 vf6C();
    virtual u32 vf70();
    virtual void vf74();
    virtual void vf88() {
    } // removed from every vtable in the image
    virtual void vf8C();
    virtual void vf90() {
    } // removed from every vtable in the image
    virtual bool vf94(bool now); // probably whether to turn on the player behind it
    virtual u32 vf98(u32 no);

    void FUN_00531368(const MtVector3& from, const MtVector3& to); // turns the enemy from one point to another
    bool FUN_00531594();
    bool FUN_00531a30(f32 range); // probably whether the target is in reach
    u32 FUN_00531d0c();           // probably picks what to do about the unit it is after
    u32 FUN_00531eac();
    u32 FUN_00532200();
    u32 FUN_005323d8();
    uCharaBase* FUN_00532e50(bool now); // probably the player behind it that it will turn on
    void FUN_00532044();                // counts the timers down
    u32 FUN_00532124(u32 no);           // probably picks a turn or an attack by where it faces
    u32 FUN_00532d44();
    bool FUN_0053301c(f32 limit, bool wait); // probably whether it faces too far away
    bool FUN_00533458();                     // probably whether it can grab

    // How far the direction it faces is from the given angles. The name is ours.
    f32 getTurnFrom(UnkAngle angle) const;

    // Takes off now and then, as if to land again later. The name is ours.
    bool checkTakeOff();

    // What to do after the current action. The name is ours.
    u32 pickNext();

    static bool isRunning(f32 timer) { // the name is ours
        return timer > 0.0f;
    }

    void init() { // the name is ours
        unk6C = -1;
        mTargetTimer = 0.0f;
        mAttackTimer = 0.0f;
        mRearAttackTimer = 0.0f;
        mDamageCount = 0;
        mDamageCountResetTimer = 0.0f;
        mDownTimer = 0.0f;
        mTakeOffCheckTimer = 10.0f;
        mLandCheckTimer = 10.0f;
        mRearAttackCount = 0;
        unk98 = 0.0f;
    }

    uMercePopokarimu* unk68;
    s32 unk6C;
    f32 mTargetTimer;
    f32 mAttackTimer;
    f32 mRearAttackTimer;
    s32 mDamageCount;
    f32 mDamageCountResetTimer;
    f32 mDownTimer;
    f32 mTakeOffCheckTimer;
    f32 mLandCheckTimer;
    s32 mRearAttackCount;
    bool unk94;
    f32 unk98;
};

inline f32 uMercePopokarimuThink::getTurnFrom(UnkAngle angle) const {
    return FUN_004e6230(unk68->unk1124 - angle.y);
}

inline bool uMercePopokarimuThink::checkTakeOff() {
    if (unk68->unk1384 != 1 && !(unk68->unk1154 & 0x501008) && !isRunning(mTakeOffCheckTimer)) {
        mTakeOffCheckTimer = DAT_008ac6c0;
        if (unk68->FUN_004f8518(100) <= DAT_008ac6b4) {
            mLandCheckTimer = DAT_008ac6cc;
            if (!unk68->FUN_005130a0()) {
                return true;
            }
        }
    }
    return false;
}

} // namespace mercs

#endif
