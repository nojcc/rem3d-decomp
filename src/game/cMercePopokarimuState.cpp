#include "game/cMercePopokarimuState.h"
#include "game/FrameTime.h"
#include "game/sCharaBase.h"
#include "game/getPosition.h"
#include "game/sNetworkManage.h"
#include "game/uPlayer.h"

namespace mercs {

extern template class Unk00899720<sCharaBase>;

MtObject* cMercePopokarimuState::MyDTI::newInstance() const {
    return 0;
}
MT_NEW_INSTANCE(cMercePopokarimuStateWait)
MT_NEW_INSTANCE(cMercePopokarimuStateWalkBgn)
MT_NEW_INSTANCE(cMercePopokarimuStateWalk)
MT_NEW_INSTANCE(cMercePopokarimuStateWalkEnd)
MT_NEW_INSTANCE(cMercePopokarimuStateWalkStop)
MT_NEW_INSTANCE(cMercePopokarimuStateRunBgn)
MT_NEW_INSTANCE(cMercePopokarimuStateRun)
MT_NEW_INSTANCE(cMercePopokarimuStateRunEnd)
MT_NEW_INSTANCE(cMercePopokarimuStateStamp)
MT_NEW_INSTANCE(cMercePopokarimuStateTurn)
MT_NEW_INSTANCE(cMercePopokarimuStateThreat)
MT_NEW_INSTANCE(cMercePopokarimuStateTakeOff)
MT_NEW_INSTANCE(cMercePopokarimuStateFly)
MT_NEW_INSTANCE(cMercePopokarimuStateLand)
MT_NEW_INSTANCE(cMercePopokarimuStateAtckArm)
MT_NEW_INSTANCE(cMercePopokarimuStateAtckJump)
MT_NEW_INSTANCE(cMercePopokarimuStateAtckDash)
MT_NEW_INSTANCE(cMercePopokarimuStateAtckDive)
MT_NEW_INSTANCE(cMercePopokarimuStateDamage)
MT_NEW_INSTANCE(cMercePopokarimuStateToDown)
MT_NEW_INSTANCE(cMercePopokarimuStateDown)
MT_NEW_INSTANCE(cMercePopokarimuStateGetup)
MT_NEW_INSTANCE(cMercePopokarimuStateDmgFall)
MT_NEW_INSTANCE(cMercePopokarimuStateDie)
MT_NEW_INSTANCE(cMercePopokarimuStateWarpIn)
MT_NEW_INSTANCE(cMercePopokarimuStateWarpOut)

MtVector3 cMercePopokarimuState::FUN_0052e694(uMercePopokarimu* enemy) {
    MtVector3 look;
    if (unk0D) {
        Unk005e41f4& follow = enemy->unkE88;
        follow.FUN_005e41f4(true);
        follow.unk230 = unk10;
        look = follow.getUnk220();
    } else {
        enemy->unkE88.FUN_005e41f4(false);
        look = unk10;
    }
    enemy->unk1260 = look;
    return look;
}

#ifdef NON_MATCHING
// Same length; the original branches to the store of unk0D for no command, where this predicates it.
void cMercePopokarimuState::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    const Param* entry = static_cast<const Param*>(param);
    if (entry) {
        enemy->setUnk1128(entry->unk08);
        enemy->setUnk1124(entry->unk18);
        unk0D = entry->unk1C;
        if (enemy->mpTarget) {
            unk10 = getPosition(static_cast<uCoord*>(enemy->mpTarget));
            return;
        }
    } else {
        unk0D = false;
    }
    unk10 = getPosition(enemy);
    enemy->unk1220->vf44(enemy->FUN_004fab58());
}
#endif

cMercePopokarimuStateWait::~cMercePopokarimuStateWait() {
}

void cMercePopokarimuStateWait::vf30(uCharaBase* chara) {
    static_cast<uMercePopokarimu*>(chara)->unk1388 = 0.0f;
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateWait::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 1;
    if (enemy->mMotion[0].mMotionNo != 0) {
        enemy->vf64(0, 0, 20.0f, 0.0f, 1.0f);
    }
    enemy->unk1388 = DAT_00814930[enemy->unk1224];
}
#endif

#ifdef NON_MATCHING
// Only the registers of 1.0f and the frame rate, and the order of their loads, differ.
void cMercePopokarimuStateWait::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    f32 time = toSeconds(enemy->mDeltaTime);
    enemy->unk1388 -= time;
    if (enemy->unk1388 < 0.0f) {
        enemy->unk1150 = 1;
    }
    uModel::Motion& motion = enemy->mMotion[0];
    if (motion.mState & 4) {
        enemy->unk1150 = 1;
    }
}
#endif

cMercePopokarimuStateWalkBgn::~cMercePopokarimuStateWalkBgn() {
}

void cMercePopokarimuStateWalkBgn::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

void cMercePopokarimuStateWalkBgn::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    enemy->vf64(5, 4, 15.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
    enemy->FUN_004fb548(9, 1);
}

#ifdef NON_MATCHING
// One instruction short: the original keeps a zero in a saved register for the last argument.
void cMercePopokarimuStateWalkBgn::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->FUN_005131a0();
    if ((enemy->mMotion[0].mState & 4) && enemy->FUN_006fcb10()) {
        enemy->unk1220->vf4C(2, 0, 0);
    }
}
#endif

cMercePopokarimuStateWalk::~cMercePopokarimuStateWalk() {
}

void cMercePopokarimuStateWalk::vf30(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unkE88.FUN_005e3ecc();
    enemy->FUN_005ed948();
}

#ifdef NON_MATCHING
// Two instructions short; registers differ, and the original copies chara once more.
void cMercePopokarimuStateWalk::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    if (enemy->mMotion[0].mMotionNo != 1) {
        enemy->vf64(1, 0, 0.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
        enemy->unk1390 = DAT_008ac6f0;
    }
    if (unk0D) {
        enemy->unkE88.FUN_005e3fe8(unk10, false, 80.0f, 4.5f);
        enemy->unkE88.FUN_005e41f4(false);
    }
    enemy->FUN_004fb548(9, 1);
}
#endif

#ifdef NON_MATCHING
// Only the registers of chara and the state differ.
void cMercePopokarimuStateWalk::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    MtVector3 target = FUN_0052e694(enemy);
    enemy->FUN_004f87e0(target, 0);
    enemy->FUN_005131a0();
    MtVector3 pos = getPosition(enemy);
    if (unk0D) {
        f32 x = unk10.x - pos.x;
        f32 y = unk10.y - pos.y;
        f32 z = unk10.z - pos.z;
        if (x * x + y * y + z * z < 40000.0f) {
            enemy->unk1150 = 1;
        }
    }
}
#endif

cMercePopokarimuStateWalkEnd::~cMercePopokarimuStateWalkEnd() {
}

void cMercePopokarimuStateWalkEnd::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

void cMercePopokarimuStateWalkEnd::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    enemy->vf64(8, 4, 15.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
    enemy->FUN_004fb548(9, 1);
}

void cMercePopokarimuStateWalkEnd::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->FUN_005131a0();
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateWalkStop::~cMercePopokarimuStateWalkStop() {
}

void cMercePopokarimuStateWalkStop::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

void cMercePopokarimuStateWalkStop::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    enemy->vf64(8, 4, 0.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
    enemy->FUN_004fb548(9, 1);
}

#ifdef NON_MATCHING
// The original also keeps a zero in a saved register, for the last argument of vf4C.
void cMercePopokarimuStateWalkStop::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->FUN_005131a0();
    u32 step = FUN_006ffb90();
    uModel::Motion& motion = enemy->mMotion[0];
    switch (step) {
        case 0:
            if (motion.mState & 4) {
                FUN_0050c860(1);
                enemy->vf64(5, 4, 15.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
            }
            break;
        case 1:
            if ((motion.mState & 4) && enemy->FUN_006fcb10()) {
                enemy->unk1220->vf4C(2, 0, 0);
            }
            break;
    }
}
#endif

cMercePopokarimuStateRunBgn::~cMercePopokarimuStateRunBgn() {
}

void cMercePopokarimuStateRunBgn::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

void cMercePopokarimuStateRunBgn::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    enemy->vf64(12, 4, 15.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
    enemy->FUN_004fb548(9, 1);
}

#ifdef NON_MATCHING
// One instruction short: the original keeps a zero in a saved register for the last argument.
void cMercePopokarimuStateRunBgn::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    if ((enemy->mMotion[0].mState & 4) && enemy->FUN_006fcb10()) {
        enemy->unk1220->vf4C(6, 0, 0);
    }
}
#endif

cMercePopokarimuStateRun::~cMercePopokarimuStateRun() {
}

void cMercePopokarimuStateRun::vf30(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unkE88.FUN_005e3ecc();
    enemy->FUN_005ed948();
}

#ifdef NON_MATCHING
// Two instructions short; registers differ, and the original copies chara once more.
void cMercePopokarimuStateRun::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    if (enemy->mMotion[0].mMotionNo != 11) {
        enemy->vf64(11, 0, 0.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
        enemy->unk1390 = DAT_008ac6f0;
    }
    if (unk0D) {
        enemy->unkE88.FUN_005e3fe8(unk10, false, 80.0f, 4.5f);
        enemy->unkE88.FUN_005e41f4(false);
    }
    enemy->FUN_004fb548(9, 1);
}
#endif

#ifdef NON_MATCHING
// Only the registers of chara and the state differ.
void cMercePopokarimuStateRun::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    MtVector3 target = FUN_0052e694(enemy);
    enemy->FUN_004f87e0(target, 0);
    enemy->FUN_005131a0();
    MtVector3 pos = getPosition(enemy);
    if (unk0D) {
        f32 x = unk10.x - pos.x;
        f32 y = unk10.y - pos.y;
        f32 z = unk10.z - pos.z;
        if (x * x + y * y + z * z < 40000.0f) {
            enemy->unk1150 = 1;
        }
    }
}
#endif

cMercePopokarimuStateRunEnd::~cMercePopokarimuStateRunEnd() {
}

void cMercePopokarimuStateRunEnd::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

void cMercePopokarimuStateRunEnd::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    enemy->vf64(13, 4, 10.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
    enemy->FUN_004fb548(9, 1);
}

void cMercePopokarimuStateRunEnd::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateStamp::~cMercePopokarimuStateStamp() {
}

void cMercePopokarimuStateStamp::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    enemy->vf64(4, 4, 10.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
}

void cMercePopokarimuStateStamp::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->FUN_005131a0();
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateTurn::~cMercePopokarimuStateTurn() {
}

void cMercePopokarimuStateTurn::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 16;
    u32 no;
    switch (enemy->mStateManager->unk3C) {
        case 9:
            no = 16;
            break;
        case 10:
            no = 17;
            break;
        case 12:
            enemy->unk1384 = 1;
            enemy->unk1154 = 8;
            no = 39;
            break;
        default:
            no = 15;
            break;
    }
    uModel::Motion& motion = enemy->mMotion[0];
    if (motion.mMotionNo != no || (motion.mState & 4)) {
        enemy->vf64(no, 4, 15.0f, 0.0f, 1.0f);
    }
}

void cMercePopokarimuStateTurn::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateThreat::~cMercePopokarimuStateThreat() {
}

void cMercePopokarimuStateThreat::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateThreat::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    enemy->vf64(34, 4, 15.0f, 0.0f, 1.0f);
    enemy->FUN_004fb548(7, 1);
}
#endif

void cMercePopokarimuStateThreat::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateTakeOff::~cMercePopokarimuStateTakeOff() {
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateTakeOff::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 34;
    enemy->vf64(40, 4, 20.0f, 0.0f, 1.0f);
}
#endif

#ifdef NON_MATCHING
// Same length; only the registers differ, and one load of the motion's state.
void cMercePopokarimuStateTakeOff::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    uModel::Motion& motion = enemy->mMotion[0];
    if (FUN_006ffb90() == 0) {
        if (motion.mPrevFrame > 40.0f) {
            enemy->unk1384 = 1;
            enemy->unk1154 |= 8;
            FUN_0050c860(1);
        }
    } else if (FUN_006ffb90() == 1) {
        if (motion.mState & 4) {
            enemy->unk1150 = 1;
        }
    }
}
#endif

cMercePopokarimuStateFly::~cMercePopokarimuStateFly() {
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateFly::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 9;
    enemy->unk1384 = 1;
    if (enemy->mMotion[0].mMotionNo != 38) {
        enemy->vf64(38, 0, 10.0f, 0.0f, 1.0f);
    }
}
#endif

void cMercePopokarimuStateFly::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    cMerceState::vf2C(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateLand::~cMercePopokarimuStateLand() {
}

void cMercePopokarimuStateLand::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateLand::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 74;
    enemy->unk1384 = 1;
    if (enemy->mMotion[0].mMotionNo != 38) {
        enemy->vf64(38, 0, 10.0f, 0.0f, 1.0f);
    }
    enemy->FUN_004fb548(8, 1);
}
#endif

#ifdef NON_MATCHING
// Same length; a zero is kept in another register and the call to vf64 is set up in another order.
void cMercePopokarimuStateLand::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    uModel::Motion& motion = enemy->mMotion[0];
    if (FUN_006ffb90() == 0) {
        FUN_0050c860(1);
    } else if (FUN_006ffb90() == 1) {
        if (motion.mPrevFrame > 0.0f) {
            enemy->unk1154 = 2;
            enemy->unk1384 = 0;
            FUN_0050c860(2);
        }
    } else if (FUN_006ffb90() == 2) {
        if (motion.mState & 4) {
            enemy->vf64(41, 4, 10.0f, 0.0f, 1.0f);
            FUN_0050c860(3);
        }
    } else if (FUN_006ffb90() == 3) {
        if (motion.mState & 4) {
            enemy->unk1150 = 1;
        }
    }
}
#endif

cMercePopokarimuStateAtckArm::~cMercePopokarimuStateAtckArm() {
}

void cMercePopokarimuStateAtckArm::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateAtckArm::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x1000;
    enemy->vf64(26, 4, 10.0f, 0.0f, 1.0f);
    enemy->FUN_004fb548(0, 2);
    unk20 = false;
}
#endif

void cMercePopokarimuStateAtckArm::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    cMerceState::vf2C(chara);
    if (!unk20 && enemy->FUN_004fc878(static_cast<uCharaBase*>(enemy->mpTarget), 0, 1)) {
        enemy->mMotionSe->FUN_005ac85c(300, enemy->mPos);
        unk20 = true;
    }
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateAtckJump::~cMercePopokarimuStateAtckJump() {
}

#ifdef NON_MATCHING
// Only the registers of the stores differ.
void cMercePopokarimuStateAtckJump::vf30(uCharaBase* chara) {
    chara->mStageAdj->unk07 = 1;
    chara->mStageAdj->unk70 = true;
    chara->mStageAdj->unk71 = 0;
    chara->FUN_005ed948();
}
#endif

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateAtckJump::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x1000;
    enemy->vf64(27, 4, 10.0f, 0.0f, 1.0f);
    enemy->FUN_004fb548(1, 1);
    enemy->FUN_004fb04c(2, 1);
    enemy->mStageAdj->unk07 = 0;
    enemy->mStageAdj->unk70 = false;
    enemy->mStageAdj->unk71 = 1;
    unk20 = enemy->mPos.y;
}
#endif

#ifdef NON_MATCHING
// Three instructions short: the original keeps 0.0f and a zero byte in saved registers from the start.
void cMercePopokarimuStateAtckJump::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    cMerceState::vf2C(chara);
    if (FUN_006ffb90() == 0) {
        if (enemy->mPos.y < unk20) {
            FUN_0050c860(1);
        } else {
            unk20 = enemy->mPos.y;
        }
    } else if (FUN_006ffb90() == 1) {
        if (enemy->mStageAdj->unk74 & 1) {
            enemy->vf64(29, 4, 0.0f, 0.0f, 1.0f);
            enemy->mStageAdj->unk07 = 1;
            enemy->mStageAdj->unk70 = true;
            enemy->mStageAdj->unk71 = 0;
            FUN_0050c860(2);
        }
    } else if (FUN_006ffb90() == 2) {
        if (enemy->mMotion[0].mState & 4) {
            enemy->unk1150 = 1;
        }
    }
    enemy->unk138C = DAT_008149b4[enemy->unk1224];
}
#endif

#ifdef NON_MATCHING
// Nine instructions short: the original stores the offset to the stack and copies the joint's matrix through two
// base registers. Registers and the order of a few loads differ too.
void cMercePopokarimuStateAtckDash::vf2C(uCharaBase* chara) {
    cMerceState::vf2C(chara);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    uModel::Motion& motion = enemy->mMotion[0];
    if (FUN_006ffb90() == 0) {
        if (motion.mState & 4) {
            enemy->vf64(11, 0, 0.0f, 0.0f, 1.0f);
            FUN_0050c860(1);
        }
    } else if (FUN_006ffb90() == 1) {
        uCharaBase* other = enemy->FUN_004f9f58();
        if (other) {
            const MtVector3& goal = other->mPos;
            MtVector3 rest = goal - enemy->mPos;
            if (DAT_008ac69c * DAT_008ac69c > rest.lengthSq()) {
                enemy->vf64(28, 4, 10.0f, 0.0f, 1.0f);
                FUN_0050c860(2);
            }
        }
    } else if (FUN_006ffb90() == 2) {
        if (motion.mState & 4) {
            enemy->unk1150 = 1;
        }
    }

    uCharaBase* target = sCharaBase::getInstance()->FUN_004ecb48(sNetworkManage::getInstance()->FUN_005e2e24());
    if (target) {
        f32 forward = 0.0f;
        f32 side = 0.0f;
        MtVector3 pos;
        MtVector3 to;
        bool right = true;
        if (FUN_006ffbbc() < 2) {
            MtMatrix matrix = enemy->getJoint(0)->unk08;
            pos = MtVector3(matrix.v[3].x, matrix.v[3].y, matrix.v[3].z);
            to = target->mPos;
            MtVector3 offset = to - pos;
            right = offset.x * matrix.v[0].x + offset.y * matrix.v[0].y + offset.z * matrix.v[0].z >= 0.0f;
            f32 height = pos.y - to.y;
            if (!(offset.x * matrix.v[2].x + offset.y * matrix.v[2].y + offset.z * matrix.v[2].z >= 0.0f &&
                  height >= DAT_008ac6dc && DAT_008ac6d8 >= height)) {
                if (FUN_006ffbbc() == 1) {
                    enemy->FUN_004faac8();
                }
                FUN_0050c948(2);
            }
            f32 direction = getDirection(pos, to, enemy->getAngle());
            f32 distance = offset.length();
            forward = cosf(direction) * distance;
            side = sinf(direction) * distance;
        }
        if (FUN_006ffbbc() == 0) {
            if (forward < DAT_008ac6d0 && side < DAT_008ac6d4) {
                enemy->vf104();
                enemy->unk1398 = false;
                unk21 = false;
                FUN_0050c948(1);
            }
        } else if (FUN_006ffbbc() == 1) {
            if (enemy->FUN_004fb9c4()) {
                if (target->mStateManager->unk3C != 15 && target->mStateManager->unk3C != 14) {
                    target->mStateManager->FUN_00518514(right ? 15 : 14, 0, 0);
                    static_cast<uPlayer*>(target)->mItemPack->FUN_004fed24(true);
                }
                enemy->FUN_004faac8();
                FUN_0050c948(2);
            } else {
                uCharaBase* player = enemy->FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24());
                if (player && player->unkCB0.test(9)) {
                    enemy->FUN_004faac8();
                    FUN_0050c948(2);
                }
                if (motion.mMotionNo == 28) {
                    if (motion.mSequence[0] & 1) {
                        unk21 = true;
                    } else if (unk21) {
                        enemy->FUN_004faac8();
                        FUN_0050c948(2);
                    }
                }
            }
        }
    }
    enemy->unk138C = DAT_008149b4[enemy->unk1224];
}
#endif

cMercePopokarimuStateAtckDash::~cMercePopokarimuStateAtckDash() {
}

void cMercePopokarimuStateAtckDash::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
    static_cast<uMercePopokarimu*>(chara)->FUN_004faac8();
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateAtckDash::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x1000;
    enemy->vf64(12, 4, 15.0f, 0.0f, 1.0f);
    enemy->FUN_004fb548(3, 2);
    FUN_0050c948(0);
}
#endif

#ifdef NON_MATCHING
// Ten instructions short, in the same places as AtckDash.
void cMercePopokarimuStateAtckDive::vf2C(uCharaBase* chara) {
    cMerceState::vf2C(chara);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    uModel::Motion& motion = enemy->mMotion[0];
    if (motion.mState & 4) {
        enemy->unk1150 = 1;
    }

    uCharaBase* target = sCharaBase::getInstance()->FUN_004ecb48(sNetworkManage::getInstance()->FUN_005e2e24());
    if (target) {
        f32 forward = 0.0f;
        f32 side = 0.0f;
        MtVector3 pos;
        MtVector3 to;
        bool right = true;
        if (FUN_006ffbbc() < 2) {
            MtMatrix matrix = enemy->getJoint(0)->unk08;
            pos = MtVector3(matrix.v[3].x, matrix.v[3].y, matrix.v[3].z);
            to = target->mPos;
            MtVector3 offset = to - pos;
            right = offset.x * matrix.v[0].x + offset.y * matrix.v[0].y + offset.z * matrix.v[0].z >= 0.0f;
            f32 height = pos.y - to.y;
            if (!(offset.x * matrix.v[2].x + offset.y * matrix.v[2].y + offset.z * matrix.v[2].z >= 0.0f &&
                  height >= DAT_008ac6ec && DAT_008ac6e8 >= height)) {
                if (FUN_006ffbbc() == 1) {
                    enemy->FUN_004faac8();
                }
                FUN_0050c948(2);
            }
            f32 direction = getDirection(pos, to, enemy->getAngle());
            f32 distance = offset.length();
            forward = cosf(direction) * distance;
            side = sinf(direction) * distance;
        }
        if (FUN_006ffbbc() == 0) {
            if (forward < DAT_008ac6e0 && side < DAT_008ac6e4) {
                enemy->vf104();
                enemy->unk1398 = false;
                unk21 = false;
                FUN_0050c948(1);
            }
        } else if (FUN_006ffbbc() == 1) {
            if (enemy->FUN_004fb9c4()) {
                if (target->mStateManager->unk3C != 15 && target->mStateManager->unk3C != 14) {
                    target->mStateManager->FUN_00518514(right ? 15 : 14, 0, 0);
                    static_cast<uPlayer*>(target)->mItemPack->FUN_004fed24(true);
                }
                enemy->FUN_004faac8();
                FUN_0050c948(2);
            } else {
                uCharaBase* player = enemy->FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24());
                if (player && player->unkCB0.test(9)) {
                    enemy->FUN_004faac8();
                    FUN_0050c948(2);
                }
                if (motion.mSequence[0] & 1) {
                    unk21 = true;
                } else if (unk21) {
                    enemy->FUN_004faac8();
                    FUN_0050c948(2);
                }
            }
        }
    }
}
#endif

cMercePopokarimuStateAtckDive::~cMercePopokarimuStateAtckDive() {
}

void cMercePopokarimuStateAtckDive::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
    chara->mStageAdj->setUnk71(false);
    static_cast<uMercePopokarimu*>(chara)->FUN_004faac8();
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateAtckDive::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x1008;
    enemy->unk1384 = 1;
    enemy->vf64(42, 4, 10.0f, 0.0f, 1.0f);
    enemy->FUN_004fb548(6, 1);
    enemy->mStageAdj->unk71 = 1;
    FUN_0050c948(0);
}
#endif

cMercePopokarimuStateDamage::~cMercePopokarimuStateDamage() {
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateDamage::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x100000;
    u32 no;
    switch (enemy->mStateManager->unk3C) {
        case 24:
            no = 20;
            break;
        case 25:
            no = 43;
            break;
        case 26:
            no = 21;
            break;
        default:
            no = 19;
            break;
    }
    enemy->vf64(no, 4, 10.0f, 0.0f, 1.0f);
}
#endif

void cMercePopokarimuStateDamage::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateToDown::~cMercePopokarimuStateToDown() {
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateToDown::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x300000;
    enemy->vf64(22, 4, 15.0f, 0.0f, 1.0f);
}
#endif

void cMercePopokarimuStateToDown::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateDown::~cMercePopokarimuStateDown() {
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateDown::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x300000;
    enemy->vf64(23, 0, 20.0f, 0.0f, 1.0f);
}
#endif

cMercePopokarimuStateGetup::~cMercePopokarimuStateGetup() {
}

#ifdef NON_MATCHING
// Only the order of the moves and loads that set up the call differs.
void cMercePopokarimuStateGetup::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x300000;
    enemy->vf64(24, 4, 15.0f, 0.0f, 1.0f);
}
#endif

void cMercePopokarimuStateGetup::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    cMerceState::vf2C(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMercePopokarimuStateDmgFall::~cMercePopokarimuStateDmgFall() {
}

#ifdef NON_MATCHING
// Same length; the registers of x and z and the order of the moves that set up the call differ.
void cMercePopokarimuStateDmgFall::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x300008;
    enemy->unk1384 = 1;
    const MtVector4& row = enemy->unk25C->unk08.v[3];
    MtVector3 joint(row.x, row.y, row.z);
    if (enemy->mPos.y < joint.y) {
        joint.y = (joint.y - enemy->mPos.y) * 0.5f;
        enemy->mPos = joint;
    }
    enemy->vf64(44, 4, 0.0f, 0.0f, 1.0f);
}
#endif

#ifdef NON_MATCHING
// Same length; a zero is loaded before the branch and the call to vf64 is set up in another order.
void cMercePopokarimuStateDmgFall::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    cMerceState::vf2C(chara);
    if (FUN_006ffb90() == 0) {
        FUN_0050c860(1);
    } else if (FUN_006ffb90() == 1) {
        if (enemy->mStageAdj->unk74 & 1) {
            enemy->unk1154 &= ~8;
            enemy->unk1384 = 0;
            enemy->vf64(45, 4, 30.0f, 0.0f, 1.0f);
            FUN_0050c860(2);
        }
    } else if (FUN_006ffb90() == 2) {
        if (enemy->mMotion[0].mState & 4) {
            enemy->unk1150 = 1;
        }
    }
}
#endif

cMercePopokarimuStateDie::~cMercePopokarimuStateDie() {
}

#ifdef NON_MATCHING
// One instruction longer: the original moves the motion number into its register earlier and predicates one move less.
void cMercePopokarimuStateDie::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 0x400000;
    u32 no = 35;
    if (enemy->mStateManager->unk3C == 32) {
        no = 36;
    }
    enemy->vf64(no, 4, 15.0f, 0.0f, 1.0f);
    enemy->mMotionSe->FUN_005ac85c(40, enemy->mPos);
    enemy->mStageAdj->unk05 = 0;
    enemy->mAttackCollision->FUN_005ed954(false);
    enemy->mDamageCollision->FUN_005ed954(false);
}
#endif

void cMercePopokarimuStateDie::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    if (FUN_006ffb90() == 0) {
        if (enemy->mMotion[0].mState & 4) {
            enemy->unkCB0.set(0);
            FUN_0050c860(1);
        }
    }
}

cMercePopokarimuStateWarpIn::~cMercePopokarimuStateWarpIn() {
}

#ifdef NON_MATCHING
// One instruction short: the joint number is passed and the arguments of vf64 are loaded in another order.
void cMercePopokarimuStateWarpIn::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    enemy->unk1394 = arg;
    enemy->vf64(4, 0, 10.0f, 0.0f, 1.0f);
    {
        cCharaEffect::Handle effect;
        enemy->mCharaEffect->FUN_005c4e58(19, -1, &effect);
        MtMatrix matrix = enemy->getJoint(0)->unk08;
        effect.FUN_005c6694(matrix);
        enemy->mMotionSe->FUN_005ac85c(301, enemy->mPos);
        unk30 = DAT_008ac6fc * 30.0f;
        unk28 = enemy->mScale.x;
        unk24 = DAT_008149e0;
        unk2C = (unk28 - unk24) / unk30;
        unk20 = DAT_008ac6f8;
    }
}

// One instruction short; the loads of the timers and the call to vfC8 are set up in another order.
void cMercePopokarimuStateWarpIn::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    switch (FUN_006ffb90()) {
        case 0:
            unk20 -= toSeconds(enemy->mDeltaTime);
            if (unk20 < 0.0f) {
                FUN_0050c860(1);
            }
            break;
        case 1: {
            MtVector3 scale = enemy->mScale;
            unk30 -= enemy->mDeltaTime;
            if (unk30 > 0.0f) {
                f32 step = enemy->mDeltaTime * unk2C;
                scale.x -= step;
                scale.y -= step;
                scale.z -= step;
                if (scale.y <= DAT_008149e0) {
                    scale = MtVector3(DAT_008149e0, DAT_008149e0, DAT_008149e0);
                }
            } else {
                FUN_0050c860(2);
                scale = MtVector3(DAT_008149e0, DAT_008149e0, DAT_008149e0);
            }
            enemy->mScale = scale;
            break;
        }
        case 2:
            if (enemy->FUN_006fcb10()) {
                enemy->vfC8(34, 0, 0);
            }
            break;
    }
}
#endif

void cMercePopokarimuStateWarpIn::vf30(uCharaBase* chara) {
    chara->unk04_10 |= 2;
    chara->mStageAdj->setUnk04(true);
    MtVector3 scale = static_cast<uMercePopokarimu*>(chara)->unk13A8;
    chara->mScale = scale;
}

cMercePopokarimuStateWarpOut::~cMercePopokarimuStateWarpOut() {
}

#ifdef NON_MATCHING
// Two instructions short: the address of unk13A8 is not kept and the stores after it are in another order.
void cMercePopokarimuStateWarpOut::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    enemy->vf64(4, 0, 10.0f, 0.0f, 1.0f);
    enemy->unk04_10 &= ~2;
    enemy->mStageAdj->setUnk04(false);
    enemy->mStageAdj->setUnk130(true);
    enemy->FUN_005133b4(enemy->unk1394);
    enemy->FUN_00513190();
    unk28 = enemy->unk13A8.x;
    unk30 = DAT_008ac708 * 30.0f;
    unk24 = DAT_008149e0;
    unk2C = (unk28 - unk24) / unk30;
    unk20 = DAT_008ac700;
    enemy->mScale = MtVector3(DAT_008149e0, DAT_008149e0, DAT_008149e0);
}

// One instruction short: the second clamp is predicated where the original branches, and registers differ.
void cMercePopokarimuStateWarpOut::vf2C(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    switch (FUN_006ffb90()) {
        case 0:
            unk20 -= toSeconds(enemy->mDeltaTime);
            if (unk20 < 0.0f) {
                cCharaEffect::Handle effect;
                enemy->mCharaEffect->FUN_005c4e58(20, -1, &effect);
                MtMatrix matrix = enemy->getJoint(0)->unk08;
                effect.FUN_005c6694(matrix);
                enemy->mMotionSe->FUN_005ac85c(302, enemy->mPos);
                enemy->FUN_004fb868(0x1000, enemy->mPos);
                unk20 = DAT_008ac704;
                FUN_0050c860(1);
            }
            break;
        case 1:
            unk20 -= toSeconds(enemy->mDeltaTime);
            if (unk20 < 0.0f) {
                enemy->vf64(4, 0, 10.0f, 0.0f, 1.0f);
                enemy->unk04_10 |= 2;
                enemy->mStageAdj->setUnk04(true);
                uCharaBase* target = enemy->FUN_004fab58();
                if (target) {
                    UnkAngle angle = enemy->getAngle();
                    angle.y = enemy->FUN_004e6cb4(target->mPos);
                    enemy->FUN_00639878(angle);
                }
                FUN_0050c860(2);
            }
            break;
        case 2: {
            MtVector3 scale = enemy->mScale;
            unk30 -= enemy->mDeltaTime;
            if (unk30 >= 0.0f) {
                f32 step = enemy->mDeltaTime * unk2C;
                scale.x += step;
                scale.y += step;
                scale.z += step;
                if (scale.y >= unk28) {
                    scale = MtVector3(unk28, unk28, unk28);
                }
            } else {
                FUN_0050c860(3);
                scale = MtVector3(unk28, unk28, unk28);
            }
            enemy->mScale = scale;
            break;
        }
        case 3:
            if (enemy->mMotion[0].mState & 4) {
                enemy->unk1150 = 1;
            }
            break;
    }
}
#endif

void cMercePopokarimuStateWarpOut::vf30(uCharaBase* chara) {
    chara->unk04_10 |= 2;
    chara->mStageAdj->setUnk04(true);
    MtVector3 scale = static_cast<uMercePopokarimu*>(chara)->unk13A8;
    chara->mScale = scale;
}

} // namespace mercs
