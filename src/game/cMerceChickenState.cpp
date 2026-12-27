#include "game/cMerceChickenState.h"

namespace mercs {

MtObject* cMerceChickenState::MyDTI::newInstance() const {
    return 0;
}
MT_NEW_INSTANCE(cMerceChickenStateWait)
MT_NEW_INSTANCE(cMerceChickenStateMove)
MT_NEW_INSTANCE(cMerceChickenStateEscape)
MT_NEW_INSTANCE(cMerceChickenStateJump)

#ifdef NON_MATCHING
// Only the registers of chara and param are swapped.
void cMerceChickenState::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    const Param* entry = static_cast<const Param*>(param);
    if (entry) {
        enemy->setUnk1128(entry->unk04.FUN_007048c8());
        enemy->setUnk1124(entry->unk0A.toFloat());
    }
}
#endif

cMerceChickenStateWait::~cMerceChickenStateWait() {
}

void cMerceChickenStateWait::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceChickenState::vf18(chara, arg, param);
    uMerceChicken* chicken = static_cast<uMerceChicken*>(chara);
    u32 no;
    switch (chicken->mStateManager->unk3C) {
        case 1:
            no = 1;
            break;
        case 2:
            no = 3;
            break;
        default:
            no = 0;
            break;
    }
    if (chicken->mMotion[0].mMotionNo != no) {
        chicken->vf64(no, 0, 15.0f, 0.0f, 1.0f);
    }
}

void cMerceChickenStateWait::vf2C(uCharaBase* chara) {
    uMerceChicken* chicken = static_cast<uMerceChicken*>(chara);
    if (chicken->mMotion[0].mState & 4) {
        chicken->unk1150 = 1;
    }
}

cMerceChickenStateMove::~cMerceChickenStateMove() {
}

#ifdef NON_MATCHING
// Only the order of the moves that set up the call differs.
void cMerceChickenStateMove::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceChickenState::vf18(chara, arg, param);
    uMerceChicken* chicken = static_cast<uMerceChicken*>(chara);
    chicken->FUN_004f7dd8(0, (arg & 1) ? 10 : 11, 15.0f, 0.0f, 1.0f, 0);
    unk14 = static_cast<s32>(arg) % 5 + 3;
}
#endif

void cMerceChickenStateMove::vf2C(uCharaBase* chara) {
    uMerceChicken* chicken = static_cast<uMerceChicken*>(chara);
    chicken->FUN_0050582c(chicken->unk14ac * 0.5f);
    if (chicken->mMotion[0].mState & 4) {
        if (--unk14 <= 0) {
            chicken->unk1150 = 1;
        }
    }
}

cMerceChickenStateEscape::~cMerceChickenStateEscape() {
}

#ifdef NON_MATCHING
// One instruction short: chara is moved to r0 earlier, and the store of the speed comes before the arguments.
void cMerceChickenStateEscape::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceChickenState::vf18(chara, arg, param);
    uMerceChicken* chicken = static_cast<uMerceChicken*>(chara);
    if (chicken->mMotion[0].mMotionNo != 12) {
        chicken->unk14b8 = 0.65f;
        chicken->FUN_004f7dd8(0, 12, 15.0f, 0.0f, 0.65f, 0);
    }
}
#endif

void cMerceChickenStateEscape::vf2C(uCharaBase* chara) {
    uMerceChicken* chicken = static_cast<uMerceChicken*>(chara);
    f32 speed = chicken->unk14b8;
    if (speed < 0.85f) {
        speed += chicken->mDeltaTime * ((0.85f - 0.65f) / 60.0f);
        if (speed > 0.85f) {
            speed = 0.85f;
        }
        chicken->unk14b8 = speed;
    }
    chicken->mMotion[0].mSpeed = speed;
    chicken->FUN_0050582c(chicken->unk14ac);
}

cMerceChickenStateJump::~cMerceChickenStateJump() {
}

void cMerceChickenStateJump::vf30(uCharaBase* chara) {
    uMerceChicken* chicken = static_cast<uMerceChicken*>(chara);
    chicken->FUN_00505410(false);
    Unk005ed758* part = chicken->unkCFC->FUN_005ed758(0);
    if (part) {
        part->unkEA = 0;
        part->unkE9 = 0;
    }
}

void cMerceChickenStateJump::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceChickenState::vf18(chara, arg, param);
    uMerceChicken* chicken = static_cast<uMerceChicken*>(chara);
    if (chicken->mMotion[0].mMotionNo != 13) {
        chicken->FUN_004f7e14(0, 13, 15.0f, 0.0f, 0.65f, 0);
    }
    if (chicken->mStateManager->unk3C == 6) {
        Unk005ed758* part = chicken->unkCFC->FUN_005ed758(0);
        if (part) {
            part->unkEA = 1;
            part->unkE9 = 1;
        }
    }
}

#ifdef NON_MATCHING
// The original copies the velocity and then copies that copy as a block, in 36 bytes of stack; the statement that
// does this is not known. 120 instructions against 134.
void cMerceChickenStateJump::vf2C(uCharaBase* chara) {
    uMerceChicken* chicken = static_cast<uMerceChicken*>(chara);
    chicken->FUN_0050582c(chicken->unk14ac * (chicken->mStateManager->unk3C != 6 ? 1.0f : 1.5f));
    u32 step = FUN_006ffb90();
    uModel::Motion& motion = chicken->mMotion[0];
    switch (step) {
        case 0:
            if (motion.mState & 4) {
                chicken->FUN_004f7dd8(0, 14, 15.0f, 0.0f, 1.0f, 0);
                chicken->unk14c0 = MtVector3(0.0f, 20.0f, 17.5f);
                chicken->unk14d0 = MtVector3(0.0f, -1.5f, 0.0f);
                chicken->FUN_00505410(true);
                FUN_0050c860(1);
            }
            break;
        case 1: {
            chicken->FUN_0050524c();
            MtVector3 velocity = chicken->unk14c0;
            if (velocity.y < 0.0f && (chicken->unkCF8->unk74 & 1)) {
                chicken->FUN_004f7e14(0, 15, 15.0f, 0.0f, 1.0f, 0);
                chicken->FUN_00505410(false);
                FUN_0050c860(2);
            }
            break;
        }
        case 2:
            if (motion.mState & 4) {
                chicken->unk1150 = 1;
            }
            break;
    }
    if (chicken->mStateManager->unk3C == 6) {
        Unk005ed758* part = chicken->unkCFC->FUN_005ed758(0);
        if (part && part->unk331) {
            chicken->unkD1C->FUN_005ac7f8(300);
        }
    }
}
#endif

} // namespace mercs
