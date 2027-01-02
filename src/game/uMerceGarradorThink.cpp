#include "game/uMerceGarradorThink.h"
#include <math.h>
#include "engine/MtNullptr.h"
#include "engine/Unk0066de50.h"
#include "engine/sCollision.h"
#include "game/FrameTime.h"
#include "game/cAttackParam.h"
#include "game/cCharaStateManager.h"
#include "game/cFightCollision.h"
#include "game/cMerceGarradorStateNet.h"
#include "game/cSkillManager.h"
#include "game/cStageAdjust.h"
#include "game/getDistanceSq.h"
#include "game/sNetworkManage.h"
#include "game/uPlayer.h"
#include "game/uWeapon.h"

namespace mercs {

// NON_MATCHING: the original calls the default constructor for its temporary, where this inlines it.
#ifdef NON_MATCHING
uMerceGarradorThink::uMerceGarradorThink(uCharaBase* chara) : unk68(0), unkC0(false), mpHitTarget(0) {
    uMerceGarradorThink();
    if (chara) {
        unk38 = chara;
        mThinkMode = chara->unkCC0;
        unk68 = static_cast<uMerceGarrador*>(chara);
    }
}
#endif

// NON_MATCHING: the original calls the default constructor, where this inlines it.
#ifdef NON_MATCHING
MT_NEW_INSTANCE(uMerceGarradorThink)
#endif

uMerceGarradorThink::~uMerceGarradorThink() {
}

void uMerceGarradorThink::vf74() {
    unk68 = static_cast<uMerceGarrador*>(unk38);
    mActionNo = unk68->mStateManager->unk3C;
    FUN_00521cd8();
    FUN_00520114();
}

void uMerceGarradorThink::vf58() {
    unk78.unk00 = -1;
    unk78.unk08 = DAT_008edab0;
    unk90.unk00 = -1;
    unk90.unk08 = DAT_008edab0;
    unkA8.unk00 = -1;
    unkA8.unk08 = DAT_008edab0;
    setStep(0);
    vf44(nullptr);
}

void uMerceGarradorThink::vf5C() {
    runOpeningSteps();
}

void uMerceGarradorThink::vf4C(u32 no, u32 arg, const void* param) {
    unk28.unk28_16 = 0;
    unk48 = 0.0f;
    if (!param) {
        param = unk68->FUN_005095a4();
    }
    uMerceThink::vf4C(no, arg, param);
}

void uMerceGarradorThink::vf44(uCharaBase* target) {
    if (!target) {
        unk44 = unk68->FUN_004fab58();
    } else {
        unk44 = target;
        const MtVector3& pos = target->mPos;
        unk90.unk08 = pos;
        if (unk90.unk00 <= 3) {
            unk90.unk00 = 3;
        }
    }
}

u32 uMerceGarradorThink::vf70() {
    return unk68->unk1194 & 0x100 ? -1 : 23;
}

// NON_MATCHING: the original holds -1 in the register of the result from the start and returns through it, and takes
// the offset of unk1186 from its constants.
#ifdef NON_MATCHING
u32 uMerceGarradorThink::vf6C() {
    u32 no = -1;
    uMerceGarrador* enemy = unk68;
    if (!(enemy->unk1194 & 0x100)) {
        u32 flags = enemy->unk1188;
        if (flags & 0x10) {
            no = 21;
        } else if (flags & 1) {
            no = 20;
        } else if (!(enemy->unk1194 & 1)) {
            if (flags & 0x40) {
                no = enemy->unk1138 == 1 ? 18 : 19;
            } else if (enemy->unk1186) {
                if ((flags & 4) && mActionNo == 5) {
                    no = 21;
                } else if (flags & 8) {
                    no = 20;
                } else {
                    no = enemy->unk1138 == 1 ? 18 : 19;
                }
            }
        }
    }
    return no;
}
#endif

void uMerceGarradorThink::vf78() {
}

u32 uMerceGarradorThink::vf7C(u32 no) {
    switch (no) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 12:
        case 13:
        case 14:
            no = 0;
            unk68->FUN_004f3bbc(0);
            break;
    }
    return no;
}

void uMerceGarradorThink::vf60() {
    uMerceGarrador* enemy = unk68;
    mActionNo = enemy->mStateManager->unk3C;
    if (mActionNo != 0x80000000 && enemy->unk1150) {
        vf4C(23, 0, 0);
    }
    uMerceThink::vf60();
}

void uMerceGarradorThink::vf68() {
    FUN_004fd8d4();
    if (!FUN_004fda6c(unk68)) {
        FUN_004fd31c();
    }
}

// NON_MATCHING: the original keeps the angle in s0 until it has set up the result of the cast, and only then saves
// it, where this saves it at once. The numbers of the saved registers differ with that.
#ifdef NON_MATCHING
// Where an angle about the y axis points. The name is ours.
static inline MtVector3 getForward(f32 angle) {
    return MtVector3(sinf(angle), 0.0f, cosf(angle));
}

bool uMerceGarradorThink::FUN_00521b58(f32 near, f32 far, f32 height) {
    bool hit = false;
    f32 angle = unk68->getAngle().y;
    MtVector3 hitPos;
    uWeapon::UnkEB0 result;
    MtVector3 offset = getForward(angle);
    offset *= 1.0f / offset.length() * near;
    MtVector3 from = unk68->mPos + offset;
    from.y += height;
    offset *= 1.0f / offset.length() * far;
    MtVector3 to = unk68->mPos + offset;
    to.y += height;
    if (FUN_005f0910(sCollision::getInstance(), from, to, &hitPos, 0, &result, 8, sCollision::ATTRIBUTE_BITS) & 4 &&
        result.unk40 == sCollision::ATTRIBUTE_BITS) {
        hit = true;
    }
    return hit;
}
#endif

// NON_MATCHING: the original calls FUN_00522174, which this inlines for lack of other callers. Apart from that it
// keeps a zero in a saved register and loads its constants in another order.
#ifdef NON_MATCHING
void uMerceGarradorThink::FUN_00521cd8() {
    vf44(nullptr);
    unk48 += toSeconds(unk68->mDeltaTime);
    mHateDecTimer -= toSeconds(unk68->mDeltaTime);
    if (mHateDecTimer < 0.0f) {
        mHateDecTimer = 2.0f;
        if (unk90.unk00 > 0) {
            unk90.unk00--;
        }
    }
    unk78.unk00 = unk68->FUN_0050889c(unk78.unk08);
    mCanCloseAttack = FUN_00522174();
    if (mCanCloseAttack) {
        if (unk90.unk00 < 2) {
            unk90.unk00++;
        }
        unk90.unk08 = static_cast<uCharaBase*>(unk68->mpTarget)->mPos;
    } else if (unk78.unk00 > 0) {
        s32 hate = unk78.unk00 * 2.5f;
        if (unk90.unk00 < hate || (unk90.unk00 == hate && unk90.unk08 != unk78.unk08)) {
            unk90.unk08 = unk78.unk08;
            unk90.unk00 = hate + 2;
        }
    }
    if (unk90.unk00 <= 0) {
        mNoObstacle = false;
    } else {
        mNoObstacle = !unk68->FUN_004f1ea0(MtVector3(unk68->mPos), MtVector3(unk90.unk08));
    }
    if (mSearchTimer >= 0.0f) {
        mSearchTimer -= toSeconds(unk68->mDeltaTime);
    }
    mActionNo = unk68->mStateManager->unk3C;
}
#endif

void uMerceGarradorThink::FUN_00521350() {
    if (!unk68->unk1150 && !isNewNoise() && !mCanCloseAttack) {
        return;
    }
    switch (getHateLevel()) {
        case -1:
            if (unk68->unk1150) {
                u32 no = mActionNo != 1;
                unk3C = -1;
                vf4C(no, 0, nullptr);
            }
            break;
        case 0:
            if (unk68->FUN_004fc714(unk68->mPos, unk90.unk08, unk68->getAngle().y) == 3) {
                vf4C(6, 0, nullptr);
            } else if (!FUN_00520600()) {
                FUN_00522894();
            }
            break;
        case 1:
            if (unk68->FUN_004fc714(unk68->mPos, unk90.unk08, unk68->getAngle().y) == 3) {
                vf4C(6, 0, nullptr);
            } else if (!FUN_00520600()) {
                FUN_00522494();
            }
            break;
    }
}

// NON_MATCHING: in the comparison of the two places of isNewNoise, the original loads the one heard last into s1 and
// the other into s0, this the other way round.
#ifdef NON_MATCHING
void uMerceGarradorThink::FUN_00521504() {
    if (FUN_005209d0()) {
        return;
    }
    if (unk68->mStageAdj->unk74 & 4) {
        vf4C(6, 0, nullptr);
        return;
    }
    if (!(unk68->getMotion(0)->mState & 4) && !isNewNoise() && !mCanCloseAttack) {
        if (mSearchTimer < 0.0f) {
            unkC0 = mNoObstacle;
            vf4C(mActionNo, 0, nullptr);
            return;
        }
        if (unkC0 && mNoObstacle) {
            unkC0 = false;
            vf4C(mActionNo, 0, nullptr);
            return;
        }
    }
    switch (getHateLevel()) {
        case -1:
            FUN_00522894();
            break;
        case 0:
            if (unk68->FUN_004fc714(unk68->mPos, unk90.unk08, unk68->getAngle().y) == 3) {
                vf4C(6, 0, nullptr);
            } else if (!FUN_00520600()) {
                FUN_00522894();
            }
            break;
        case 1:
            if (unk68->FUN_004fc714(unk68->mPos, unk90.unk08, unk68->getAngle().y) == 3) {
                vf4C(6, 0, nullptr);
            } else if (!FUN_00520600()) {
                FUN_00522494();
            }
            break;
    }
}
#endif

void uMerceGarradorThink::FUN_0052204c() {
    if (getHateLevel() == 1 && mActionNo == 6 && unk68->getMotion(0)->mSequence[0] & 0x40000000) {
        unk68->unk1150 = 1;
    }
    if (!unk68->unk1150) {
        return;
    }
    if (mActionNo == 2 && unk68->FUN_004fc714(unk68->mPos, unk90.unk08, unk68->getAngle().y) == 3) {
        vf4C(6, 0, nullptr);
    }
    switch (getHateLevel()) {
        case -1:
        case 0:
            FUN_00522894();
            break;
        case 1:
            if (!FUN_00520600()) {
                FUN_00522494();
            }
            break;
    }
}

// NON_MATCHING: the original takes other registers, and works out the addresses of the two positions after loading
// their heights.
#ifdef NON_MATCHING
bool uMerceGarradorThink::FUN_00522174() {
    uPlayer* target = static_cast<uPlayer*>(unk68->mpTarget);
    if (target && !target->isFlag(2) && target->mActiveStatus != 2) {
        const MtVector3& pos = unk68->mPos;
        const MtVector3& targetPos = target->mPos;
        if (!(fabsf(targetPos.y - pos.y) > 150.0f) && !(getDistanceSq(pos, targetPos) > 40000.0f)) {
            return true;
        }
    }
    return false;
}
#endif

void uMerceGarradorThink::FUN_00522210() {
    uCharaBase* target = unk68->FUN_004fab58();
    if (!target) {
        return;
    }
    if (sNetworkManage::getInstance()->FUN_005e35cc() && !unk68->FUN_004f3304(target)) {
        return;
    }
    if (!unk68->unk1150 && !isNewNoise() && !mCanCloseAttack) {
        return;
    }
    switch (getHateLevel()) {
        case -1:
            if (unk68->unk1150) {
                u32 no = mActionNo != 1;
                unk3C = -1;
                vf4C(no, 0, 0);
            }
            break;
        case 0:
            FUN_00522894();
            break;
        case 1:
            FUN_00522494();
            break;
    }
}

void uMerceGarradorThink::FUN_0052233c() {
    if (FUN_005209d0()) {
        return;
    }
    if (unk68->mStageAdj->unk74 & 4) {
        vf4C(6, 0, nullptr);
        return;
    }
    if (!unk68->unk1150 && !isNewNoise() && !mCanCloseAttack) {
        return;
    }
    switch (getHateLevel()) {
        case -1:
            if (unk68->unk1150) {
                u32 no = mActionNo != 1;
                unk3C = -1;
                vf4C(no, 0, nullptr);
            }
            break;
        case 0:
            FUN_00522894();
            break;
        case 1:
            FUN_00522494();
            break;
    }
}

void uMerceGarradorThink::FUN_0052114c() {
    if (FUN_005209d0()) {
        return;
    }
    if (mSearchTimer < 0.0f) {
        if (!mNoObstacle || unkC0) {
            mSearchTimer = 5.0f;
            unkC0 = true;
            vf4C(mActionNo, 0, nullptr);
            return;
        }
    } else if (unkC0 && mNoObstacle) {
        unkC0 = false;
        vf4C(mActionNo, 0, nullptr);
        return;
    }
    switch (getHateLevel()) {
        case -1:
            if (unk68->getMotion(0)->mState & 4) {
                unk68->unk1150 = 1;
            }
            FUN_00522894();
            break;
        case 0:
            if (!FUN_00520600()) {
                if (unk68->getMotion(0)->mState & 4) {
                    unk68->unk1150 = 1;
                }
                FUN_00522894();
            }
            break;
        case 1:
            if (!FUN_00520600()) {
                FUN_00522494();
            }
            break;
    }
}

void uMerceGarradorThink::FUN_00522464(cMerceGarradorStateBaseNet* net) {
    net->unk12.FUN_0054437c(unk90);
    net->unk1A.FUN_0054437c(unkA8);
    net->unk22 = unkC0;
}

// NON_MATCHING: the original keeps net and the address of unk90 in each other's registers.
#ifdef NON_MATCHING
void uMerceGarradorThink::FUN_005226d0(const cMerceGarradorStateBaseNet* net) {
    unk90 = net->unk12.FUN_007056e0();
    unkA8 = net->unk1A.FUN_007056e0();
}
#endif

// NON_MATCHING: one word more. The original reads mSkillManager of the target with one load, where this adds first.
#ifdef NON_MATCHING
void uMerceGarradorThink::FUN_005224fc() {
    Unk005ed758* attack = unk68->mAttackCollision->FUN_005ed758(unk68->mAttackParam->FUN_005ad4e4(3)->unk54);
    if (attack) {
        Unk005e5688* hit = attack->FUN_005e5688(0);
        if (hit) {
            mpHitTarget = hit->unk90;
            f32 value = DAT_0090dc70.FUN_0066dd6c() * (1.0f / 4294967296.0f);
            f32 rate = mpHitTarget->mSkillManager->FUN_005aa11c();
            u32 arg = rate > 0.0f && value <= rate;
            if (mpHitTarget->vfA4() || static_cast<s32>(unk68->unk1224) < 6) {
                arg += 2;
            }
            cMerceGarradorStateCriticalHitNet net;
            unk68->FUN_00509ac8(&net);
            vf4C(15, arg, &net);
            return;
        }
    }
    if (unk68->getMotion(0)->getMotionNo() == 3 && FUN_00521b58(250.0f, 350.0f, 150.0f)) {
        vf4C(17, 0, nullptr);
        return;
    }
    if (unk68->unk1150 || (unk68->mStageAdj->unk74 & 4)) {
        vf4C(16, 0, nullptr);
    }
}
#endif

// NON_MATCHING: four words. The original keeps the zero of the members in another register.
#ifdef NON_MATCHING
uMerceGarradorThink::uMerceGarradorThink() : unk68(0), unkC0(false), mpHitTarget(0) {
    unk78.unk00 = -1;
    unk90.unk00 = -1;
    unkA8.unk00 = -1;
}
#endif

void uMerceGarradorThink::FUN_00522494() {
    u32 no;
    switch (mActionNo) {
        case 0:
        case 1:
            no = 2;
            break;
        default:
            if (!unk68->unk1150) {
                return;
            }
            no = 5;
            unkC0 = !mNoObstacle;
            mSearchTimer = 5.0f;
            break;
    }
    unk3C = 1;
    vf4C(no, 0, 0);
}

void uMerceGarradorThink::FUN_00522760() {
    if (!unk68->unk1150) {
        return;
    }
    switch (getHateLevel()) {
        case -1:
            FUN_00522894();
            break;
        case 0:
            if (unk68->FUN_004fc714(unk68->mPos, unk90.unk08, unk68->getAngle().y) == 3) {
                vf4C(6, 0, nullptr);
                break;
            }
            if (!FUN_00520600()) {
                FUN_00522894();
            }
            break;
        case 1:
            if (unk68->FUN_004fc714(unk68->mPos, unk90.unk08, unk68->getAngle().y) == 3) {
                vf4C(6, 0, nullptr);
                break;
            }
            if (!FUN_00520600()) {
                FUN_00522494();
            }
            break;
    }
}

void uMerceGarradorThink::FUN_00522894() {
    u32 no;
    switch (mActionNo) {
        case 0:
        case 1:
            no = 2;
            break;
        case 2:
        case 3:
            if (!unk68->unk1150) {
                return;
            }
            no = 4;
            break;
        default:
            if (!unk68->unk1150) {
                return;
            }
            no = 3;
            break;
    }
    unk3C = 0;
    vf4C(no, 0, nullptr);
}

} // namespace mercs
