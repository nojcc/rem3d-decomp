#include "game/uMercePopokarimuThink.h"
#include "engine/sMain.h"
#include "game/FrameTime.h"
#include "game/cMercePopokarimuStateNet.h"
#include "game/classId.h"
#include "game/getPosition.h"
#include "game/cMercePopokarimuState.h"
#include "game/cCharaStateManager.h"

namespace mercs {

MT_NEW_INSTANCE(uMercePopokarimuThink)

// NON_MATCHING: for 33 and 34 the original loads unk1394, stores 8 and then stores 8 again; what chose between the
// two equal values is not known.
#ifdef NON_MATCHING
void uMercePopokarimuThink::vf4C(u32 no, u32 arg, const void* param) {
    if (unk68->unk1385) {
        no = 13;
        unk68->unk1385 = false;
    }
    switch (no) {
        case 0:
        case 16:
            unk48 = 0.66f;
            break;
        case 2:
        case 6:
            unk48 = 0.66f;
        default:
            unk48 = 8.0f;
            break;
    }
    if (no == 2 || no == 6) {
        cMercePopokarimuStateNet net;
        net.unk08 = unk68->getUnk1128();
        net.unk18 = unk68->unk1124;
        net.unk1C = unk94;
        uMerceThink::vf4C(no, 0, &net);
        return;
    }
    uMerceThink::vf4C(no, arg, param);
}
#endif

#ifdef NON_MATCHING
// The original calls FUN_00532044, which is inlined here while the file has no other call of it.
void uMercePopokarimuThink::vf68() {
    FUN_004fd8d4();
    FUN_00532044();
    if (!FUN_004fda6c(unk68)) {
        FUN_004fd31c();
    }
}
#endif

#ifdef NON_MATCHING
// The same number of instructions: the original stores the target's position after taking the offset.
u32 uMercePopokarimuThink::FUN_00532d44() {
    uCharaBase* other = unk68->FUN_004f9f58();
    if (!other) {
        return FUN_00531eac();
    }
    const MtVector3& to = other->mPos;
    u32 no = 0;
    unk68->setUnk1128(to);
    MtVector3 offset = to - unk68->mPos;
    FUN_00531368(unk68->mPos, to);
    if (FUN_0053301c(0.52359885f, true)) {
        no = FUN_00532124(0);
    }
    f32 distanceSq = offset.lengthSq();
    if (DAT_008ac6a0 * DAT_008ac6a0 > distanceSq && unk68->FUN_004f8518(100) < 75) {
        no = 21;
    }
    return no;
}
#endif

#ifdef NON_MATCHING
// The same instructions but for one more in the original, with registers swapped after the distance is taken.
u32 uMercePopokarimuThink::FUN_00531d0c() {
    u32 no = 0;
    if (unk68->unk1384 == 1) {
        no = 16;
    }
    uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
    if (!target) {
        return no;
    }
    const MtVector3& to = target->mPos;
    MtVector3 offset = to - unk68->mPos;
    u32 act = 1;
    f32 distanceSq = offset.lengthSq();
    if (DAT_008ac690 * DAT_008ac690 > distanceSq) {
        act = 17;
    }
    if (unk68->unk1384 && !(unk68->unk1154 & 0x501060) && !isRunning(mLandCheckTimer)) {
        u32 next = 17;
        mLandCheckTimer = DAT_008ac6cc;
        if (FUN_0053301c(0.52359885f, true)) {
            next = FUN_00532124(next);
        }
        return next;
    }
    switch (act) {
        case 0:
            return FUN_00531eac();
        case 1:
            return FUN_005323d8();
        case 17: {
            uCharaBase* other = FUN_00532e50(true);
            if (other) {
                vf44(other);
                return FUN_00532d44();
            }
            if (vf94(true)) {
                return FUN_00532200();
            }
            return FUN_005323d8();
        }
    }
    return no;
}
#endif

u32 uMercePopokarimuThink::FUN_00531eac() {
    if (checkTakeOff()) {
        return 15;
    }
    u32 no = 0;
    if (unk68->unk1384 == 1) {
        no = 16;
    } else if (!FUN_0053301c(1.0471977f, false)) {
        if (unk68->FUN_004f8518(100) < DAT_008ac6a8) {
            no = 13;
        }
    }
    uCharaBase* other = unk68->FUN_004f9f58();
    if (other) {
        const MtVector3& to = other->mPos;
        unk68->setUnk1128(to);
        FUN_00531368(unk68->mPos, to);
        if (FUN_0053301c(0.52359885f, true)) {
            no = FUN_00532124(no);
        }
    }
    return no;
}

#ifdef NON_MATCHING
// Two instructions short: the original has this and the other unit in each other's registers, and places the
// early return after the arm that warps.
u32 uMercePopokarimuThink::FUN_00532200() {
    uCharaBase* other = unk68->FUN_004f9f58();
    if (!other || !(other->getBeFlag() == 2 || other->getBeFlag() == 1)) {
        return FUN_00531eac();
    }
    u32 no = 0;
    if (unk68->unk1384 == 1) {
        no = 16;
        MtVector3 pos = other->mPos;
        if (unk68->FUN_00514100(pos)) {
            no = 22;
        }
    } else {
        MtVector3 offset = other->mPos - unk68->mPos;
        f32 distanceSq = offset.lengthSq();
        if (DAT_008ac694 * DAT_008ac694 > distanceSq) {
            no = 18;
        } else if (DAT_008ac698 * DAT_008ac698 > distanceSq) {
            if (!unk68->FUN_00514320()) {
                no = 19;
            } else {
                no = 20;
            }
        } else if (DAT_008ac69c * DAT_008ac69c > distanceSq) {
            no = 20;
        }
    }
    const MtVector3& to = other->mPos;
    unk68->setUnk1128(to);
    FUN_00531368(unk68->mPos, to);
    if (FUN_0053301c(0.52359885f, true)) {
        return FUN_00532124(no);
    }
    return vf98(no);
}
#endif

#ifdef NON_MATCHING
// Three instructions short: the two positions handed to FUN_004f1ea0 are built in the other order.
u32 uMercePopokarimuThink::FUN_005323d8() {
    u32 no = 0;
    if (unk68->unk1384 == 1) {
        no = 16;
    }
    uCharaBase* other = unk68->FUN_004f9f58();
    if (other) {
        const MtVector3& to = other->mPos;
        unk68->setUnk1128(to);
        FUN_00531368(unk68->mPos, to);
        if (FUN_00531a30(600.0f) && unk68->mpTarget) {
            MtVector3 from = getPosition(unk68);
            if (!unk68->FUN_004f1ea0(from, getPosition(static_cast<uCoord*>(unk68->mpTarget)))) {
                return FUN_00531eac();
            }
        }
        if (!unk68->unk1384) {
            if (checkTakeOff()) {
                return 15;
            }
            MtVector3 offset = to - unk68->mPos;
            f32 distanceSq = offset.lengthSq();
            u32 flag = unk68->unk1154 & 2;
            if (DAT_008ac680 * DAT_008ac680 > distanceSq) {
                if (!flag) {
                    no = 1;
                }
            } else if (!flag) {
                no = 5;
            }
        }
        if (FUN_0053301c(0.52359885f, true)) {
            no = FUN_00532124(no);
        }
    }
    return no;
}
#endif

#ifdef NON_MATCHING
// Two instructions short: the original's frame is four bytes larger with the two vectors the other way round,
// and the state of the player is tested with predicated instructions.
uCharaBase* uMercePopokarimuThink::FUN_00532e50(bool now) {
    if (unk68->mVitality <= 0.0f) {
        return 0;
    }
    if (!now) {
        if (isRunning(mRearAttackTimer)) {
            mRearAttackTimer -= toSeconds(unk68->mDeltaTime);
        }
        if (isRunning(mRearAttackTimer)) {
            return 0;
        }
        f32 wait = 2.5f;
        uCharaBase* other = unk68->FUN_004f9f58();
        if (other && (other->getBeFlag() == 2 || other->getBeFlag() == 1)) {
            wait = DAT_008ac874[unk68->unk1224];
        }
        mRearAttackTimer = wait;
    }
    if (DAT_0081495c[unk68->unk1224] > mRearAttackCount && unk68->unk1150 && (unk68->unk1154 & 0x1019) &&
        unk68->unk1384 != 1) {
        MtVector3 pos = unk68->mPos;
        uCharaBase* target = unk68->FUN_004fab58();
        if (target) {
            if (fabsf(getDirection(pos, target->mPos, unk68->getAngle())) >= 2.3561947f) {
                mRearAttackCount++;
                return target;
            }
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Three instructions long: the original places the case of 20 after the call of vf4C.
inline u32 uMercePopokarimuThink::pickNext() {
    u32 no = 0;
    if (unk68->unk1384 == 1) {
        no = 16;
    }
    switch (unk40) {
        case 19:
            return FUN_00531d0c();
        case 2: {
            uCharaBase* other = unk68->FUN_004f9f58();
            if (other) {
                const MtVector3& to = other->mPos;
                unk68->setUnk1128(to);
                FUN_00531368(unk68->mPos, to);
            }
            return 2;
        }
        case 4: {
            uCharaBase* other = unk68->FUN_004f9f58();
            if (other) {
                const MtVector3& to = other->mPos;
                unk68->setUnk1128(to);
                MtVector3 pos = unk68->unk1260;
                FUN_00531368(unk68->mPos, pos);
            }
            if (!FUN_0053301c(1.0471977f, true)) {
                return 4;
            }
        }
        case 3:
            return 3;
        case 5: {
            uCharaBase* other = unk68->FUN_004f9f58();
            if (other) {
                const MtVector3& to = other->mPos;
                unk68->setUnk1128(to);
                MtVector3 pos = unk68->unk1260;
                FUN_00531368(unk68->mPos, pos);
            }
            if (!FUN_0053301c(1.0471977f, true)) {
                return 6;
            }
        }
        case 6:
            return 7;
        case 13: {
            u32 next = 17;
            if (FUN_0053301c(0.52359885f, true)) {
                next = FUN_00532124(next);
            }
            return next;
        }
        case 9:
            mDownTimer = DAT_00814988[unk68->unk1224];
            return 28;
        case 10:
            return 29;
        case 15:
            return 31;
        case 16:
            return 32;
        case 17:
            return FUN_00532200();
        case 18:
            return FUN_00532d44();
        case 20: {
            no = unk68->mStateManager->unk3C;
            uCharaBase* other = unk68->FUN_004f9f58();
            if (!other) {
                other = unk68->FUN_004fab58();
                if (!other) {
                    return no;
                }
                vf44(other);
            }
            MtVector3 pos = other->mPos;
            if (unk68->FUN_00514428(pos)) {
                no = 33;
            }
            return no;
        }
        default:
            return no;
    }
}

void uMercePopokarimuThink::vf8C() {
    unk3D = false;
    vf4C(pickNext(), 0, 0);
}
#endif

u32 uMercePopokarimuThink::vf98(u32 no) {
    return no;
}

void uMercePopokarimuThink::vf58() {
    setStep(0);
    uCharaBase* target = unk68->FUN_004fab58();
    if (target) {
        vf44(target);
        unk68->FUN_004f3bbc(target);
    }
}

void uMercePopokarimuThink::vf5C() {
    runOpeningSteps();
}

void uMercePopokarimuThink::FUN_00531368(const MtVector3& from, const MtVector3& to) {
    f32 x = to.x - from.x;
    f32 z = to.z - from.z;
    f32 direction = FUN_004e6230(atan2f(x, z));
    unk68->setUnk1124(direction);
}

bool uMercePopokarimuThink::FUN_00531a30(f32 range) {
    uCharaBase* other = unk68->FUN_004f9f58();
    if (other) {
        const MtVector3& pos = other->mPos;
        MtVector3 offset = pos - unk68->mPos;
        MtVector3 flat = offset;
        flat.y = 0.0f;
        if (unk68->unk1384 == 1) {
            if (flat.lengthSq() < 550.0f * 550.0f) {
                return true;
            }
        } else if (flat.lengthSq() < range * range && fabsf(offset.y + 45.0f) < 200.0f) {
            return true;
        }
    }
    return false;
}

#ifdef NON_MATCHING
// The original's constant block starts with one more zero word, which nothing left in the image reads.
void uMercePopokarimuThink::vf10(MtPropertyList* list) {
    uMerceThink::vf10(list);
    list->FUN_002234b8(MtProperty(this, "PopokarimuAlter", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    // Target timer
    list->FUN_002234b8(MtProperty(this, "\x83^\x81[\x83Q\x83\x62\x83g\x83^\x83\x43\x83}\x81[", &mTargetTimer));
    // Attack timer
    list->FUN_002234b8(MtProperty(this, "\x8dU\x8c\x82\x83^\x83\x43\x83}\x81[", &mAttackTimer));
    // Count of attacks from behind
    list->FUN_002234b8(MtProperty(this, "\x8c\xe3\x95\xfb\x8dU\x8c\x82\x83J\x83\x45\x83\x93\x83g", &mRearAttackCount));
    // Timer of attacks from behind
    list->FUN_002234b8(MtProperty(this, "\x8c\xe3\x95\xfb\x8dU\x8c\x82\x83^\x83\x43\x83}\x81[", &mRearAttackTimer));
    // Damage count
    list->FUN_002234b8(MtProperty(this, "\x83_\x83\x81\x81[\x83W\x89\xf1\x90\x94", &mDamageCount));
    // Timer that resets the damage count
    list->FUN_002234b8(
        MtProperty(this, "\x83_\x83\x81\x81[\x83W\x89\xf1\x90\x94\x83\x8a\x83Z\x83\x62\x83g\x83^\x83\x43\x83}\x81[",
                   &mDamageCountResetTimer));
    // Timer while down
    list->FUN_002234b8(MtProperty(this, "\x83_\x83\x45\x83\x93\x92\x86\x83^\x83\x43\x83}\x81[", &mDownTimer));
    // Take-off check timer
    list->FUN_002234b8(
        MtProperty(this, "\x97\xa3\x97\xa4\x83`\x83\x46\x83\x62\x83N\x83^\x83\x43\x83}\x81[", &mTakeOffCheckTimer));
    // Landing check timer
    list->FUN_002234b8(
        MtProperty(this, "\x92\x85\x97\xa4\x83`\x83\x46\x83\x62\x83N\x83^\x83\x43\x83}\x81[", &mLandCheckTimer));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

#ifdef NON_MATCHING
// One instruction long: the first subtraction of a check timer branches where the original is predicated.
void uMercePopokarimuThink::FUN_00532044() {
    if (!unk68 || unk68->FUN_006fc884()) {
        return;
    }
    f32 time = toSeconds(unk68->mDeltaTime);
    if (mTargetTimer > 0.0f) {
        mTargetTimer -= time;
    }
    if (mDownTimer > 0.0f) {
        mDownTimer -= time;
    }
    if (!unk68->unk1384 && !(unk68->unk1154 & 8)) {
        mTakeOffCheckTimer -= time;
    }
    if (unk68->unk1384 && (unk68->unk1154 & 8)) {
        mLandCheckTimer -= time;
    }
    if (unk98 >= 0.0f) {
        unk98 -= time;
    }
}
#endif

#ifdef NON_MATCHING
// 36 bytes long: the original copies the angles as a block, though uCoord::getAngle returns them in an MtVector3.
u32 uMercePopokarimuThink::FUN_00532124(u32 no) {
    f32 angle = getTurnFrom(unk68->getAngle());
    f32 turn = fabsf(angle);
    if (unk68->unk1384 == 1) {
        no = turn >= 1.7453294f ? 12 : 16;
    } else if (turn > 2.0943954f) {
        no = 11;
    } else if (turn > 1.0471977f) {
        no = angle >= 0.0f ? 9 : 10;
    } else if (turn > 0.3490659f) {
        no = 8;
    }
    return no;
}
#endif

u32 uMercePopokarimuThink::vf70() {
    u32 no = 31;
    if (unk68->unk1384 == 1) {
        no = 30;
    }
    if (unk68->unk1154 & 0x200000) {
        no = 32;
    }
    return no;
}

void uMercePopokarimuThink::vf74() {
    unk3D = FUN_00531594();
    if (unk3D) {
        vf8C();
    }
}

#ifdef NON_MATCHING
// Two instructions short: this is not copied from r0, and one register fewer is saved.
u32 uMercePopokarimuThink::vf6C() {
    u32 no = -1;
    uMercePopokarimu* enemy = unk68;
    if (!enemy->unk1384 && !(enemy->unk1188 & 0x7fffffff)) {
        return no;
    }
    if (enemy->unk1154 & 0x200000) {
        return no;
    }
    mDamageCount++;
    mRearAttackCount = 0;
    if (enemy->unk1384 == 1 && (enemy->unk1188 & 1)) {
        mDamageCount = 3;
    }
    if ((enemy->unk1188 & 2) || mDamageCount >= 3) {
        mDamageCount = 0;
        return enemy->unk1384 == 1 ? 30 : 27;
    }
    if (enemy->unk1384 == 1) {
        return 25;
    }
    if (enemy->unk1188 & 0x200) {
        switch (enemy->unk1138) {
            case 1:
                return 26;
            case 3:
            case 4:
            case 5:
            case 6:
                return 23;
            case 2:
            case 7:
            case 8:
                return 24;
        }
    } else {
        switch (enemy->unk1138) {
            case 1:
                return 23;
            case 2:
                return 24;
        }
    }
    return no;
}
#endif

#ifdef NON_MATCHING
// One instruction short: the original does not load the enemy before the test of wait.
bool uMercePopokarimuThink::FUN_0053301c(f32 limit, bool wait) {
    if (wait && unk68->unk138C > 0.0f) {
        return false;
    }
    if (unk68->unk1384 == 1) {
        limit = 1.7627827f;
    }
    if (fabsf(getTurnFrom(unk68->getAngle())) > limit) {
        return true;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// One instruction long: the original loads the enemy again for the last call.
bool uMercePopokarimuThink::FUN_00533458() {
    if (unk68->unk1384 != 1 && unk68->unk1390 <= 0.0f) {
        uCharaBase* other = unk68->FUN_004f9f58();
        if (other && !other->unkCB0.test(0) && unk68->FUN_004f1ea0(unk68->mPos, other->mPos)) {
            return true;
        }
    }
    return false;
}
#endif

void uMercePopokarimuThink::vf60() {
    uMerceThink::vf60();
}

uMercePopokarimuThink::uMercePopokarimuThink(uCharaBase* chara) : unk94(false) {
    if (chara) {
        unk38 = chara;
        mThinkMode = chara->unkCC0;
        if (chara->FUN_006fc83c() == ID_MERCE_POPOKARIMU) {
            unk68 = static_cast<uMercePopokarimu*>(chara);
        }
    }
    init();
}

uMercePopokarimuThink::~uMercePopokarimuThink() {
}

} // namespace mercs
