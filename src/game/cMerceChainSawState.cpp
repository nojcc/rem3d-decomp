#include "game/cMerceChainSawState.h"
#include "engine/MtMath.h"
#include "game/FrameTime.h"
#include "game/Unk004e6120.h"
#include "game/classId.h"
#include "game/getPosition.h"
#include "game/Unk004fca88.h"
#include "game/sNetworkManage.h"
#include "game/uPlayer.h"
#include "game/uCameraManage.h"
#include "game/uMerceChainSaw.h"

namespace mercs {

// The DTIs of the player's side of the two cutting attacks.
extern const MtDTI DAT_008d9b88;
extern const MtDTI DAT_008d9bac;

MtObject* cMerceChainSawState::MyDTI::newInstance() const {
    return 0;
}
MT_NEW_INSTANCE(cMerceChainSawStateWait)
MT_NEW_INSTANCE(cMerceChainSawStateWalk)
MT_NEW_INSTANCE(cMerceChainSawStateTurn)
MT_NEW_INSTANCE(cMerceChainSawStateGetUp)
MT_NEW_INSTANCE(cMerceChainSawStateRun)
MT_NEW_INSTANCE(cMerceChainSawStateAtkCut)
MT_NEW_INSTANCE(cMerceChainSawStateAtkTurnCut)
MT_NEW_INSTANCE(cMerceChainSawStateAtkCritical)
MT_NEW_INSTANCE(cMerceChainSawStateDmg)
MT_NEW_INSTANCE(cMerceChainSawStateDmgStagger)
MT_NEW_INSTANCE(cMerceChainSawStateJump)
MT_NEW_INSTANCE(cMerceChainSawStateSideJump)
MT_NEW_INSTANCE(cMerceChainSawStateJumpDown)
MT_NEW_INSTANCE(cMerceChainSawStateOver1m)
MT_NEW_INSTANCE(cMerceChainSawStateOverFence)
MT_NEW_INSTANCE(cMerceChainSawStateAtkCutting)
MT_NEW_INSTANCE(cMerceChainSawStateAtkCutDown)
MT_NEW_INSTANCE(cMerceChainSawStateAtkRanbu)
MT_NEW_INSTANCE(cMerceChainSawStateDmgActBtn)
MT_NEW_INSTANCE(cMerceChainSawStateDieBomb)
MT_NEW_INSTANCE(cMerceChainSawStateDieLie)
MT_NEW_INSTANCE(cMerceChainSawStateDie)

cMerceChainSawStateWait::~cMerceChainSawStateWait() {
}

// The motion of a damage state. The name is ours.
static inline u16 getDmgMotion(u32 state) {
    switch (state) {
        case 22:
        case 28:
            return 80;
        case 23:
            return 81;
    }
    return 81;
}

// The name is ours.
static inline void setScale(uCoord* coord, MtVector3 scale) {
    coord->mScale = scale;
}

// The name is ours.
static inline void setEach(MtVector3& v, f32 value) {
    v.x = value;
    v.y = value;
    v.z = value;
    v.pad = 0.0f;
}

void cMerceChainSawStateWait::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    enemy->FUN_004f7dd8(0, enemy->mStateManager->unk3C != 0, 40.0f, 0.0f, 1.0f, 1);
    if (enemy->unk1398.f <= 0.0f) {
        enemy->unk1398.f = enemy->getUnk110C().f;
    }
}

#ifdef NON_MATCHING
// Only the order of the loads and the registers of the two times differ.
void cMerceChainSawStateWait::vf2C(uCharaBase* chara) {
    cMerceState::vf2C(chara);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    f32 time = enemy->unk1398.f;
    time -= toSeconds(enemy->mDeltaTime);
    if (time <= 0.0f) {
        time = 0.0f;
        enemy->unk1150 = 1;
    }
    enemy->unk1398.f = time;
}
#endif

cMerceChainSawStateWalk::~cMerceChainSawStateWalk() {
}

void cMerceChainSawStateWalk::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->FUN_004f7dd8(0, 10, 30.0f, 0.0f, enemy->unk1244 * enemy->unk1248, 1);
}

void cMerceChainSawStateWalk::vf2C(uCharaBase* chara) {
    cMerceState::vf2C(chara);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMerceChainSawStateTurn::~cMerceChainSawStateTurn() {
}

void cMerceChainSawStateTurn::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->FUN_004f7e14(0, 33, 60.0f, 0.0f, 1.0f, 0);
}

void cMerceChainSawStateTurn::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMerceChainSawStateGetUp::~cMerceChainSawStateGetUp() {
}

void cMerceChainSawStateGetUp::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->FUN_004f7e14(0, 95, 10.0f, 0.0f, 1.0f, 0);
}

#ifdef NON_MATCHING
// Only the register that holds the address of the motion differs.
void cMerceChainSawStateGetUp::vf2C(uCharaBase* chara) {
    const uModel::Motion* motion = &chara->mMotion[0];
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->unk1194 |= 0x100;
    if (motion->mState & 4) {
        enemy->unk1150 = 1;
    }
}
#endif

cMerceChainSawStateRun::~cMerceChainSawStateRun() {
}

#ifdef NON_MATCHING
// Only the registers of this, the character and the parameters, and the order of a few moves, differ.
void cMerceChainSawStateRun::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    const cMerceChainSawStateBaseNet* entry = static_cast<const cMerceChainSawStateBaseNet*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    unk0D = entry->unk1C;
    unk10 = enemy->mpTarget ? getPosition(static_cast<const uCoord*>(enemy->mpTarget)) : getPosition(enemy);
    if (enemy->mMotion[0].mMotionNo != 20) {
        enemy->FUN_004f7dd8(0, 20, 30.0f, 0.0f, enemy->unk1244 * enemy->unk1248, 1);
    }
    if (unk0D) {
        Unk005e41f4& follow = enemy->unkE88;
        follow.FUN_005e3fe8(unk10, false, 80.0f, 4.5f);
        follow.FUN_005e41f4(false);
    }
}
#endif

#ifdef NON_MATCHING
// The original calls FUN_0051ce9c; here it is inlined, because this is its only caller so far.
void cMerceChainSawStateRun::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    MtVector3 look = FUN_0051ce9c(enemy);
    enemy->FUN_004f87e0(look, 0);
    enemy->FUN_004faed8(200.0f, 0);
    MtVector3 pos = getPosition(enemy);
    if (unk0D) {
        if ((unk10 - pos).lengthSq() < 40000.0f) {
            enemy->unk1150 = 1;
        }
    }
}
#endif

cMerceChainSawStateAtkCut::~cMerceChainSawStateAtkCut() {
}

void cMerceChainSawStateAtkCut::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    const cMerceChainSawStateAttackNet* entry = static_cast<const cMerceChainSawStateAttackNet*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    enemy->FUN_004f7dd8(0, 1, 30.0f, 0.0f, 1.0f, 1);
    unk20 = enemy->getUnk110C().f;
    enemy->unk1394 = entry->unk1D;
    if (entry->unk1D) {
        enemy->FUN_004fb548(3, 1);
    } else {
        enemy->FUN_004fb548(0, 1);
    }
}

#ifdef NON_MATCHING
// Only the two registers that hold 0.0f and 1.0f differ.
void cMerceChainSawStateAtkCut::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    switch (FUN_006ffb90()) {
        case 0: {
            f32 step = toSeconds(enemy->mDeltaTime);
            unk20 -= step;
            if (unk20 <= 0.0f) {
                FUN_0050c860(1);
                enemy->FUN_004f7e14(0, 50, 30.0f, 0.0f, 1.0f, 0);
            }
            break;
        }
        case 1:
            enemy->FUN_004faed8(90.0f, 0);
            if (enemy->mMotion[0].mState & 4) {
                enemy->unk1150 = 1;
            }
            break;
    }
}
#endif

cMerceChainSawStateAtkTurnCut::~cMerceChainSawStateAtkTurnCut() {
}

void cMerceChainSawStateAtkTurnCut::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    const cMerceChainSawStateAttackNet* entry = static_cast<const cMerceChainSawStateAttackNet*>(param);
    enemy->FUN_004f7dd8(0, 1, 30.0f, 0.0f, 1.0f, 1);
    unk20 = enemy->getUnk110C().f;
    enemy->unk1394 = entry->unk1D;
    if (entry->unk1D) {
        enemy->FUN_004fb548(3, 1);
    } else {
        enemy->FUN_004fb548(1, 1);
    }
}

#ifdef NON_MATCHING
// Only the two registers that hold 0.0f and 1.0f differ.
void cMerceChainSawStateAtkTurnCut::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    switch (FUN_006ffb90()) {
        case 0: {
            f32 step = toSeconds(enemy->mDeltaTime);
            unk20 -= step;
            if (unk20 <= 0.0f) {
                FUN_0050c860(1);
                enemy->FUN_004f7e14(0, 52, 30.0f, 0.0f, 1.0f, 0);
            }
            break;
        }
        case 1:
            if (enemy->mMotion[0].mState & 4) {
                enemy->unk1150 = 1;
            }
            break;
    }
}
#endif

cMerceChainSawStateAtkCritical::~cMerceChainSawStateAtkCritical() {
}

void cMerceChainSawStateAtkCritical::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    const cMerceChainSawStateAttackNet* entry = static_cast<const cMerceChainSawStateAttackNet*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    enemy->FUN_004f7e14(0, 51, 30.0f, 0.0f, 1.0f, 0);
    enemy->unk1394 = entry->unk1D;
    if (entry->unk1D) {
        enemy->FUN_004fb548(3, 1);
    } else {
        enemy->FUN_004fb548(2, 1);
    }
}

void cMerceChainSawStateAtkCritical::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->FUN_004faed8(90.0f, 0);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMerceChainSawStateDmg::~cMerceChainSawStateDmg() {
}

void cMerceChainSawStateDmg::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->FUN_004f7e14(0, getDmgMotion(enemy->mStateManager->unk3C), 10.0f, 0.0f, 1.0f, 0);
    enemy->unk1194 |= 1;
    uCharaBase* other = enemy->FUN_004f9f58();
    if (other) {
        if (enemy->mStateManager->unk3C == 28) {
            MtVector3 angle = other->getAngle();
            angle.y += MT_PI;
            enemy->FUN_00639878(angle);
        } else if (enemy->mStateManager->unk3C == 29) {
            enemy->FUN_00639878(other->getAngle());
        }
    }
}

void cMerceChainSawStateDmg::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMerceChainSawStateDmgStagger::~cMerceChainSawStateDmgStagger() {
}

void cMerceChainSawStateDmgStagger::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    const cMerceChainSawStateDamageNet* entry = static_cast<const cMerceChainSawStateDamageNet*>(param);
    enemy->FUN_004f7e14(0, enemy->mStateManager->unk3C == 24 ? 100 : 105, 10.0f, 0.0f, 1.0f, 0);
    enemy->unk1194 |= 0x201;
    if (enemy->mStateManager->unk3C == 24) {
        enemy->FUN_004fbee4(enemy->vf114(), 0);
    } else {
        enemy->FUN_004fbee4(enemy->vf11C(), 0);
    }
    if (entry->unk04) {
        enemy->unk1154 = (enemy->unk1154 & ~2) | 4;
    } else {
        enemy->unk1154 = (enemy->unk1154 & ~4) | 2;
    }
    enemy->unk1150 = 0;
    unk20 = 0.0f;
}

#ifdef NON_MATCHING
// Only the two registers that hold 0.0f and 1.0f, and their loads, differ.
void cMerceChainSawStateDmgStagger::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    u32 step = FUN_006ffb90();
    const uModel::Motion& motion = enemy->mMotion[0];
    switch (step) {
        case 0:
            if (motion.mState & 4) {
                FUN_0050c860(1);
                enemy->FUN_004f7dd8(0, enemy->mStateManager->unk3C == 24 ? 101 : 106, 10.0f, 0.0f, 1.0f, 0);
                unk20 = 5.0f;
            }
            break;
        case 1: {
            f32 time = toSeconds(enemy->mDeltaTime);
            unk20 -= time;
            if (unk20 <= 0.0f) {
                FUN_0050c860(2);
                enemy->FUN_004f7e14(0, enemy->mStateManager->unk3C == 24 ? 102 : 107, 10.0f, 0.0f, 1.0f, 0);
            }
            break;
        }
        case 2:
            if (motion.mState & 4) {
                FUN_0050c860(3);
                enemy->FUN_004f7e14(0, 71, 10.0f, 0.0f, 1.0f, 0);
            }
            break;
        case 3:
            if (motion.mState & 4) {
                enemy->unk1150 = 1;
            }
            break;
    }
}
#endif

cMerceChainSawStateDie::~cMerceChainSawStateDie() {
}

void cMerceChainSawStateDie::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    enemy->FUN_004f7e14(0, 111, 30.0f, 0.0f, 1.0f, 0);
    if (!enemy->mObjectAdj->unk58) {
        enemy->mObjectAdj->FUN_005e9270(true, 0.0f);
    }
    if (!enemy->mAttackCollision->unk18) {
        enemy->mAttackCollision->FUN_005ed954(true);
    }
    if (!enemy->mDamageCollision->unk18) {
        enemy->mDamageCollision->FUN_005ed954(true);
    }
    enemy->unk1194 |= 0x800000;
    enemy->mMotionSe->FUN_005ac85c(40, enemy->mPos);
    enemy->unk13B0 = 0;
    unk20 = 3.0f;
}

#ifdef NON_MATCHING
// Registers are saved and allocated differently, and a few loads are ordered differently.
void cMerceChainSawStateDie::vf2C(uCharaBase* chara) {
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    switch (FUN_006ffb90()) {
        case 0: {
            const MtVector3& pos = enemy->mPos;
            uModel::Motion& motion = enemy->mMotion[0];
            u32 flags = motion.FUN_00643aac(0, motion.mPrevFrame, motion.mFrame) & ~motion.mPrevSequence[0];
            if (flags & 0x20000000) {
                enemy->FUN_004fb868(0x4008, pos);
            }
            if (flags & 0x40000000) {
                enemy->FUN_004fb868(0x4008, pos);
            }
            if (motion.mState & 4) {
                FUN_0050c860(1);
                enemy->FUN_004fb868(0x1007, pos);
                enemy->mCharaEffect->FUN_005c4e58(8, -1, 0);
                enemy->mMotionSe->FUN_005ac85c(44, pos);
                enemy->FUN_004f9de0();
                enemy->unk1278.FUN_005c6668();
                enemy->unk13B0 = 0;
                enemy->mDamageCollision->FUN_005ed954(false);
            }
            break;
        }
        case 1:
            FUN_0050c860(2);
            break;
        case 2:
            enemy->mAttackCollision->FUN_005ed954(false);
            enemy->mObjectAdj->FUN_005e9270(false, 0.0f);
            enemy->unk04_10 &= ~2;
            if (enemy->unk13B1) {
                enemy->unk13B1 = 0;
                enemy->FUN_004f8160();
            }
            unk20 = 3.0f;
            FUN_0050c860(3);
            break;
        case 3: {
            f32 time = toSeconds(enemy->mDeltaTime);
            unk20 -= time;
            if (unk20 <= 0.0f) {
                enemy->vf3C();
            }
            break;
        }
    }
}
#endif

cMerceChainSawStateDieLie::~cMerceChainSawStateDieLie() {
}

void cMerceChainSawStateDieLie::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    enemy->FUN_004f7e14(0, 110, 30.0f, 0.0f, 1.0f, 0);
    enemy->unk138B = 1;
    enemy->FUN_004ed208(enemy->unk1388);
    enemy->unk138E = 0;
    for (u32 i = 0; i < DAT_008145a8; i++) {
        Unk005ed758* part = enemy->mDamageCollision->FUN_005ed758(DAT_00814594[i]);
        if (part) {
            part->unkEA = 0;
            part->unkE9 = 0;
        }
    }
    unk20 = 0.0f;
}

void cMerceChainSawStateDieLie::vf2C(uCharaBase* chara) {
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    enemy->mDamageCollision->FUN_005ed954(false);
    switch (FUN_006ffb90()) {
        case 0:
            if (enemy->mMotion[0].mState & 4) {
                FUN_0050c860(1);
                unk20 = static_cast<uMerceChainSaw*>(enemy)->unk1384;
                enemy->FUN_004f7dd8(0, 115, 10.0f, 0.0f, 1.0f, 0);
                MtVector3 angle = enemy->getAngle();
                angle.y = FUN_004e61c0(angle.y + MT_PI);
                enemy->FUN_00639878(angle);
            }
            break;
        case 1: {
            f32 time = toSeconds(enemy->mDeltaTime);
            unk20 -= time;
            if (unk20 <= 0.0f) {
                unk20 = 0.0f;
                enemy->unk1150 = 1;
            }
            break;
        }
    }
}

cMerceChainSawStateDieBomb::~cMerceChainSawStateDieBomb() {
}

#ifdef NON_MATCHING
// Only the order of some moves and the registers that hold 0 differ; the original also reads
// unk13B1 through an offset from the enemy.
void cMerceChainSawStateDieBomb::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    const MtVector3& pos = enemy->mPos;
    enemy->mMotion[0].mSpeed = 0.0f;
    enemy->FUN_004fb868(0x1007, pos);
    enemy->mCharaEffect->FUN_005c4e58(8, -1, 0);
    enemy->mMotionSe->FUN_005ac85c(44, pos);
    enemy->FUN_004f9de0();
    enemy->unk1278.FUN_005c6668();
    enemy->unk13B0 = 0;
    unk20 = 3.0f;
    enemy->unk04_10 &= ~2;
    enemy->mObjectAdj->FUN_005e9270(false, 0.0f);
    enemy->mDamageCollision->FUN_005ed954(false);
    if (enemy->unk13B1) {
        enemy->unk13B1 = 0;
        enemy->FUN_004f8160();
    }
}
#endif

#ifdef NON_MATCHING
// Only the registers of this and the character, and the order of the loads of the times, differ.
void cMerceChainSawStateDieBomb::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    switch (FUN_006ffb90()) {
        case 0: {
            f32 time = toSeconds(enemy->mDeltaTime);
            unk20 -= time;
            if (unk20 <= 0.0f) {
                FUN_0050c860(1);
            }
            break;
        }
        case 1:
            enemy->vf3C();
            break;
    }
}
#endif

cMerceChainSawStateDmgActBtn::~cMerceChainSawStateDmgActBtn() {
}

#ifdef NON_MATCHING
// Only the order of the instructions that set up the call of vf64 differs.
void cMerceChainSawStateDmgActBtn::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    const cMerceChainSawStateDamageNet* entry = static_cast<const cMerceChainSawStateDamageNet*>(param);
    enemy->vf64(112, 4, 10.0f, 0.0f, 1.0f);
    enemy->unk1194 |= 0x2001;
    uCharaBase* other = enemy->FUN_004f9f58();
    if (other) {
        MtVector3 angle = other->getAngle();
        angle.y += MT_PI;
        enemy->FUN_00639878(angle);
    }
    if (entry->unk04) {
        enemy->unk1154 = (enemy->unk1154 & ~2) | 4;
    } else {
        enemy->unk1154 = (enemy->unk1154 & ~4) | 2;
    }
    if ((sNetworkManage::getInstance()->FUN_005e2e24() == 0 && (enemy->unk1154 & 4)) ||
        (sNetworkManage::getInstance()->FUN_005e2e24() == 1 && (enemy->unk1154 & 2))) {
        enemy->FUN_004fbee4(enemy->vf118(), 0);
    }
    enemy->unk1150 = 0;
}
#endif

void cMerceChainSawStateDmgActBtn::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    if (enemy->mMotion[0].mState & 4) {
        enemy->unk1150 = 1;
    }
}

cMerceChainSawStateAtkRanbu::~cMerceChainSawStateAtkRanbu() {
}

#ifdef NON_MATCHING
// Only the order of some moves and the allocation of registers differ.
void cMerceChainSawStateAtkRanbu::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    const cMerceChainSawStateBaseNet* entry = static_cast<const cMerceChainSawStateBaseNet*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    unk0D = entry->unk1C;
    unk10 = enemy->mpTarget ? getPosition(static_cast<const uCoord*>(enemy->mpTarget)) : getPosition(enemy);
    if (enemy->mMotion[0].mMotionNo != 60) {
        enemy->FUN_004f7dd8(0, 60, 30.0f, 0.0f, enemy->unk13A8 * 0.7f, 1);
    }
    enemy->unk138D = 0;
    enemy->FUN_004fb548(3, 1);
    if (unk0D) {
        Unk005e41f4& follow = enemy->unkE88;
        follow.FUN_005e3fe8(unk10, false, 80.0f, 4.5f);
        follow.FUN_005e41f4(false);
    }
}
#endif

cMerceChainSawStateAtkCutDown::~cMerceChainSawStateAtkCutDown() {
}

#ifdef NON_MATCHING
// Only the order of a few loads and moves, and the register that holds unkCB0, differ.
void cMerceChainSawStateAtkCutDown::vf30(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->mScale = MtFloat3(1.08f, 1.08f, 1.08f);
    enemy->FUN_004f90e0();
    enemy->unkCB0 &= ~2;
    enemy->FUN_004f9e5c();
}
#endif

#ifdef NON_MATCHING
// Seven or eight instructions short: the original keeps the address of mPos and stores the scale
// to the stack before copying it. Some registers and the order of a few loads differ.
void cMerceChainSawStateAtkCutDown::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    uCharaBase* other = enemy->FUN_004f9f58();
    if (other) {
        u32 bank = !other->FUN_0070dd3c() ? 1 : 2;
        other->FUN_0063ceb4(enemy->mpMotionList[bank], 14);
        other->vf64(0xe02, 6, 0.0f, 0.0f, 1.0f);
        other->FUN_0058789c();
        UnkAngle angle = enemy->getAngle();
        other->turnAbout(angle);
        const MtVector3& pos = enemy->mPos;
        other->mPos = pos;
        enemy->mStageAdj->setUnk04(false);
        enemy->mStageAdj->setUnk130(true);
        enemy->mObjectAdj->FUN_005e9270(false, 0.0f);
        other->mStateManager->FUN_005175e0(&DAT_008d9bac, 0, 0);
        setScale(enemy, MtVector3(1.0f, 1.0f, 1.0f));
        enemy->mMotionSe->FUN_005ac85c(0x12d, pos);
        enemy->FUN_004f9c58();
        enemy->FUN_004fb7c0(4);
        enemy->unkCB0 |= 2;
    }
}
#endif

#ifdef NON_MATCHING
// Two instructions short: the original keeps a zero in a saved register for the last argument.
// Registers, the stack frame and the order of some moves differ too.
void cMerceChainSawStateAtkCutDown::vf2C(uCharaBase* chara) {
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    enemy->unk1184 = 1;
    uCharaBase* other = static_cast<uCharaBase*>(FUN_004fca88(enemy->mpTarget));
    if (other) {
        switch (FUN_006ffb90()) {
            case 0:
                if (other->mStateManager->FUN_00700f08() == DAT_008d9bac.mID) {
                    FUN_0050c860(1);
                    u32 bank = !other->FUN_0070dd3c() ? 1 : 2;
                    other->FUN_0063ceb4(enemy->mpMotionList[bank], 14);
                    other->vf64(0xe02, 6, 0.0f, 0.0f, 1.0f);
                    other->FUN_0058789c();
                }
                break;
            case 1: {
                enemy->FUN_004f7e14(0, other->FUN_0070dd3c() ? 64 : 62, 30.0f, 0.0f, 1.0f, 0);
                UnkAngle angle = enemy->getAngle();
                other->turnAbout(angle);
                other->mPos = enemy->mPos;
                enemy->FUN_004fa7a0(0, other->FUN_0070dd3c() ? 3 : 1, 0);
                if (enemy->unk1194 & 0x200000) {
                    // the player's camera, by the method they share
                    uCameraManage* camera = static_cast<uPlayer*>(other)->FUN_005861c4();
                    if (++camera->mCruelType >= 4) {
                        camera->mCruelType = 3;
                    }
                }
                FUN_0050c860(2);
            }
            case 2:
                if (enemy->mMotion[0].mState & 4) {
                    enemy->unk1150 = 1;
                    enemy->mStageAdj->setUnk04(true);
                    enemy->mObjectAdj->FUN_005e9270(true, 0.0f);
                }
                break;
        }
    }
}
#endif

cMerceChainSawStateAtkCutting::~cMerceChainSawStateAtkCutting() {
}

#ifdef NON_MATCHING
// Only the order of a few loads and moves, and the register that holds unkCB0, differ.
void cMerceChainSawStateAtkCutting::vf30(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->mScale = MtFloat3(1.08f, 1.08f, 1.08f);
    enemy->FUN_004f90e0();
    enemy->unkCB0 &= ~2;
    enemy->FUN_004f9e5c();
}
#endif

#ifdef NON_MATCHING
// Seven or eight instructions short: the original keeps the address of mPos and stores the scale
// to the stack before copying it. Some registers and the order of a few loads differ.
void cMerceChainSawStateAtkCutting::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    uCharaBase* other = enemy->FUN_004f9f58();
    if (other) {
        u32 bank = !other->FUN_0070dd3c() ? 1 : 2;
        other->FUN_0063ceb4(enemy->mpMotionList[bank], 14);
        other->vf64(0xe01, 6, 0.0f, 0.0f, 0.0f);
        other->FUN_0058789c();
        UnkAngle angle = enemy->getAngle();
        other->turnAbout(angle);
        const MtVector3& pos = enemy->mPos;
        other->mPos = pos;
        enemy->mStageAdj->setUnk04(false);
        enemy->mStageAdj->setUnk130(true);
        enemy->mObjectAdj->FUN_005e9270(false, 0.0f);
        other->mStateManager->FUN_005175e0(&DAT_008d9b88, 0, 0);
        setScale(enemy, MtVector3(1.0f, 1.0f, 1.0f));
        enemy->mMotionSe->FUN_005ac85c(0x12d, pos);
        enemy->FUN_004f9c58();
        enemy->FUN_004fb7c0(4);
        enemy->unkCB0 |= 2;
    }
}
#endif

#ifdef NON_MATCHING
// One instruction long: the original keeps a zero in a saved register for the last argument.
// Registers, the stack frame and the order of some moves differ too.
void cMerceChainSawStateAtkCutting::vf2C(uCharaBase* chara) {
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    enemy->unk1184 = 1;
    uCharaBase* other = static_cast<uCharaBase*>(FUN_004fca88(enemy->mpTarget));
    if (other) {
        u32 step = FUN_006ffb90();
        const uModel::Motion& motion = enemy->mMotion[0];
        switch (step) {
            case 0:
                if (other->mStateManager->FUN_00700f08() == DAT_008d9b88.mID) {
                    FUN_0050c860(1);
                    u32 bank = !other->FUN_0070dd3c() ? 1 : 2;
                    other->FUN_0063ceb4(enemy->mpMotionList[bank], 14);
                    other->vf64(0xe01, 6, 0.0f, 0.0f, 1.0f);
                    other->FUN_0058789c();
                }
                break;
            case 1: {
                enemy->FUN_004f7e14(0, other->FUN_0070dd3c() ? 63 : 61, 30.0f, 0.0f, 1.0f, 0);
                UnkAngle angle = enemy->getAngle();
                other->turnAbout(angle);
                other->mPos = enemy->mPos;
                enemy->FUN_004fa7a0(0, other->FUN_0070dd3c() ? 2 : 0, 0);
                FUN_0050c860(2);
            }
            case 2:
                if (motion.mState & 4) {
                    FUN_0050c860(3);
                    enemy->FUN_004f7e14(0, other->FUN_0070dd3c() ? 64 : 62, 0.0f, 0.0f, 1.0f, 0);
                    enemy->FUN_004fa7a0(0, other->FUN_0070dd3c() ? 3 : 1, 0);
                }
                break;
            case 3:
                if (enemy->mMotion[0].mState & 4) {
                    enemy->unk1150 = 1;
                    enemy->mStageAdj->setUnk04(true);
                    enemy->mObjectAdj->FUN_005e9270(true, 0.0f);
                }
                break;
        }
    }
}
#endif

cMerceChainSawStateJump::~cMerceChainSawStateJump() {
}

#ifdef NON_MATCHING
// After the first store, only the registers of the address and the value differ.
void cMerceChainSawStateJump::vf30(uCharaBase* chara) {
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
    chara->mStageAdj->setUnk04(true);
    chara->mStageAdj->unk70 = true;
    chara->mSkipModel->unk04 = true;
    if (chara->FUN_006fc83c() == ID_MERCE_BIG_CHAIN_SAW) {
        chara->mNullTransScale = DAT_008edac0;
    }
}
#endif

#ifdef NON_MATCHING
// Only the registers and the order of the moves around the flags differ.
void cMerceChainSawStateJump::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    const cMerceChainSawStateBaseNet* entry = static_cast<const cMerceChainSawStateBaseNet*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    enemy->FUN_004f7e14(0, 11, 30.0f, 0.0f, 1.0f, 0);
    enemy->mMotion[0].mAttr |= 0x1009;
    enemy->mStageAdj->setUnk04(false);
    enemy->mStageAdj->unk70 = false;
    enemy->mStageAdj->setUnk130(true);
    unk64 = enemy->mPos.y;
    enemy->mSkipModel->reset();
    if (enemy->FUN_006fc83c() == ID_MERCE_BIG_CHAIN_SAW) {
        setEach(enemy->mNullTransScale, 0.8307693f);
    }
}
#endif

cMerceChainSawStateSideJump::~cMerceChainSawStateSideJump() {
}

#ifdef NON_MATCHING
// After the first store, only the registers of the address and the value differ.
void cMerceChainSawStateSideJump::vf30(uCharaBase* chara) {
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
    chara->mStageAdj->setUnk04(true);
    chara->mStageAdj->unk70 = true;
    chara->mSkipModel->unk04 = true;
}
#endif

#ifdef NON_MATCHING
// Only the registers and the order of the moves around the flags differ.
void cMerceChainSawStateSideJump::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    const cMerceChainSawStateBaseNet* entry = static_cast<const cMerceChainSawStateBaseNet*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    enemy->FUN_004f7e14(0, 10, 10.0f, 0.0f, 1.0f, 0);
    enemy->mMotion[0].mAttr |= 0x1009;
    unk20 = enemy->mPos.y;
    enemy->mSkipModel->reset();
}
#endif

cMerceChainSawStateJumpDown::~cMerceChainSawStateJumpDown() {
}

#ifdef NON_MATCHING
// After the first store, only the registers of the address and the value differ.
void cMerceChainSawStateJumpDown::vf30(uCharaBase* chara) {
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
    chara->mStageAdj->setUnk04(true);
    chara->mStageAdj->unk70 = true;
    chara->mSkipModel->unk04 = true;
}
#endif

#ifdef NON_MATCHING
// Only the registers and the order of the moves around the flags differ.
void cMerceChainSawStateJumpDown::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    const cMerceChainSawStateBaseNet* entry = static_cast<const cMerceChainSawStateBaseNet*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    enemy->FUN_004f7e14(0, 11, 30.0f, 0.0f, 1.0f, 0);
    enemy->mMotion[0].mAttr |= 0x1009;
    enemy->mStageAdj->unk44 = 0x3fffffe7;
    enemy->mSkipModel->reset();
}
#endif

cMerceChainSawStateOver1m::~cMerceChainSawStateOver1m() {
}

void cMerceChainSawStateOver1m::vf30(uCharaBase* chara) {
    chara->mSkipModel->setUnk04(true);
    chara->mNullTransScale = DAT_008edac0;
}

#ifdef NON_MATCHING
// Only the registers and the order of the moves around the flags differ.
void cMerceChainSawStateOver1m::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    const cMerceChainSawStateBaseNet* entry = static_cast<const cMerceChainSawStateBaseNet*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    enemy->FUN_004f7e14(0, 11, 30.0f, 0.0f, 1.0f, 0);
    enemy->mMotion[0].mAttr |= 0x1009;
    enemy->mSkipModel->reset();
    f32 scale = 0.9259259f;
    if (enemy->FUN_006fc83c() == ID_MERCE_BIG_CHAIN_SAW) {
        scale = 0.7692308f;
    }
    setEach(enemy->mNullTransScale, scale);
}
#endif

cMerceChainSawStateOverFence::~cMerceChainSawStateOverFence() {
}

void cMerceChainSawStateOverFence::vf30(uCharaBase* chara) {
    chara->mStageAdj->setUnk04(true);
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
    chara->mSkipModel->setUnk04(true);
}

void cMerceChainSawStateOverFence::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    const cMerceChainSawStateBaseNet* entry = static_cast<const cMerceChainSawStateBaseNet*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    enemy->FUN_004f7e14(0, 11, 30.0f, 0.0f, 1.0f, 0);
    enemy->mSkipModel->reset();
}

#ifdef NON_MATCHING
// Only the registers of the enemy and its unkE88 are swapped.
MtVector3 cMerceChainSawState::FUN_0051ce9c(uMerceEnemy* enemy) {
    MtVector3 look;
    if (unk0D) {
        Unk005e41f4& follow = enemy->unkE88;
        follow.FUN_005e41f4(true);
        follow.unk230 = unk10;
        look = follow.getUnk220();
    } else {
        enemy->unkE88.FUN_005e41f4(false);
        if (enemy->mpTarget) {
            look = static_cast<uCoord*>(enemy->mpTarget)->mPos;
        } else {
            look = unk10;
        }
    }
    enemy->unk1260 = look;
    return look;
}
#endif

} // namespace mercs
