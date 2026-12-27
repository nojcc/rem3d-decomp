#ifndef GAME_U_MERCE_POPOKARIMU_THINK_H
#define GAME_U_MERCE_POPOKARIMU_THINK_H

#include "engine/MtVector.h"
#include "game/uMercePopokarimu.h"
#include "game/uMerceThink.h"

namespace mercs {

extern f32 DAT_008ac6a0; // probably how near it pounces

// The member names that are words are our translations of the property labels.
class uMercePopokarimuThink : public uMerceThink {
    MT_CLASS(uMercePopokarimuThink)

    uMercePopokarimuThink() : unk68(0), unk94(false) {
        init();
    }
    uMercePopokarimuThink(uCharaBase* chara);
    virtual ~uMercePopokarimuThink();
    virtual void vf10(MtPropertyList* list);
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
    u32 FUN_00531eac();
    void FUN_00532044();      // counts the timers down
    u32 FUN_00532124(u32 no); // probably picks a turn or an attack by where it faces
    u32 FUN_00532d44();
    bool FUN_0053301c(f32 limit, bool wait); // probably whether it faces too far away
    bool FUN_00533458();                     // probably whether it can grab

    // How far the direction it faces is from the given angles. The name is ours.
    f32 getTurnFrom(UnkAngle angle) const;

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

} // namespace mercs

#endif
