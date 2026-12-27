#include "game/cMerceChainSawState.h"
#include "engine/sMain.h"
#include "engine/Unk008be7f0.h"
#include "game/uMerceChainSaw.h"

namespace mercs {

f32 FUN_004e61c0(f32 angle); // probably brings an angle into one turn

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
MT_NEW_INSTANCE(cMerceChainSawStateAtkCutting)
MT_NEW_INSTANCE(cMerceChainSawStateAtkCutDown)
MT_NEW_INSTANCE(cMerceChainSawStateAtkRanbu)
MT_NEW_INSTANCE(cMerceChainSawStateDmgActBtn)
MT_NEW_INSTANCE(cMerceChainSawStateDieBomb)
MT_NEW_INSTANCE(cMerceChainSawStateDieLie)
MT_NEW_INSTANCE(cMerceChainSawStateDie)

cMerceChainSawStateWait::~cMerceChainSawStateWait() {
}

// Where the last row of its matrix puts a unit. The name is ours.
static inline MtVector3 getPosition(const uCoord* coord) {
    return MtVector3(coord->unkB0.v[3].x, coord->unkB0.v[3].y, coord->unkB0.v[3].z);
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

// Frames of the game's time in seconds. The name is ours.
static inline f32 toSeconds(f32 frames) {
    f32 second = 1.0f / sMain::getInstance()->mFps;
    return frames * second;
}

#ifdef NON_MATCHING
// The original reads unk110C as an integer and moves it through the stack before storing it.
void cMerceChainSawStateWait::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    enemy->FUN_004f7dd8(0, enemy->mStateManager->unk3C != 0, 40.0f, 0.0f, 1.0f, 1);
    if (enemy->unk1398 <= 0.0f) {
        enemy->unk1398 = enemy->unk110C;
    }
}

// Only the order of the loads and the registers of the two times differ.
void cMerceChainSawStateWait::vf2C(uCharaBase* chara) {
    cMerceState::vf2C(chara);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    f32 time = enemy->unk1398;
    time -= toSeconds(enemy->mDeltaTime);
    if (time <= 0.0f) {
        time = 0.0f;
        enemy->unk1150 = 1;
    }
    enemy->unk1398 = time;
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
    const Param* entry = static_cast<const Param*>(param);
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

#ifdef NON_MATCHING
// The original reads unk110C as an integer and moves it through the stack before storing it.
void cMerceChainSawStateAtkCut::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    const Param* entry = static_cast<const Param*>(param);
    MtVector3 pos = entry->unk08;
    enemy->unk1128 = pos;
    enemy->setUnk1124(entry->unk18);
    enemy->FUN_004f7dd8(0, 1, 30.0f, 0.0f, 1.0f, 1);
    unk20 = enemy->unk110C;
    enemy->unk1394 = entry->unk1D;
    if (entry->unk1D) {
        enemy->FUN_004fb548(3, 1);
    } else {
        enemy->FUN_004fb548(0, 1);
    }
}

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

#ifdef NON_MATCHING
// The original reads unk110C as an integer and moves it through the stack before storing it.
void cMerceChainSawStateAtkTurnCut::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceChainSaw* enemy = static_cast<uMerceChainSaw*>(chara);
    const Param* entry = static_cast<const Param*>(param);
    enemy->FUN_004f7dd8(0, 1, 30.0f, 0.0f, 1.0f, 1);
    unk20 = enemy->unk110C;
    enemy->unk1394 = entry->unk1D;
    if (entry->unk1D) {
        enemy->FUN_004fb548(3, 1);
    } else {
        enemy->FUN_004fb548(1, 1);
    }
}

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
    const Param* entry = static_cast<const Param*>(param);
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
            angle.y += 3.1415927f;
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
    const DmgParam* entry = static_cast<const DmgParam*>(param);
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
    if (!enemy->unkCF4->unk58) {
        enemy->unkCF4->FUN_005e9270(0.0f, true);
    }
    if (!enemy->unkCFC->unk18) {
        enemy->unkCFC->FUN_005ed954(true);
    }
    if (!enemy->unkD00->unk18) {
        enemy->unkD00->FUN_005ed954(true);
    }
    enemy->unk1194 |= 0x800000;
    enemy->unkD1C->FUN_005ac85c(40, enemy->mPos);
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
                enemy->unkD18->FUN_005c4e58(8, -1, 0);
                enemy->unkD1C->FUN_005ac85c(44, pos);
                enemy->FUN_004f9de0();
                enemy->unk1278.FUN_005c6668();
                enemy->unk13B0 = 0;
                enemy->unkD00->FUN_005ed954(false);
            }
            break;
        }
        case 1:
            FUN_0050c860(2);
            break;
        case 2:
            enemy->unkCFC->FUN_005ed954(false);
            enemy->unkCF4->FUN_005e9270(0.0f, false);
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
        Unk005ed758* part = enemy->unkD00->FUN_005ed758(DAT_00814594[i]);
        if (part) {
            part->unkEA = 0;
            part->unkE9 = 0;
        }
    }
    unk20 = 0.0f;
}

void cMerceChainSawStateDieLie::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->unkD00->FUN_005ed954(false);
    switch (FUN_006ffb90()) {
        case 0:
            if (enemy->mMotion[0].mState & 4) {
                FUN_0050c860(1);
                unk20 = static_cast<uMerceChainSaw*>(enemy)->unk1384;
                enemy->FUN_004f7dd8(0, 115, 10.0f, 0.0f, 1.0f, 0);
                MtVector3 angle = enemy->getAngle();
                angle.y = FUN_004e61c0(angle.y + 3.1415927f);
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
    enemy->unkD18->FUN_005c4e58(8, -1, 0);
    enemy->unkD1C->FUN_005ac85c(44, pos);
    enemy->FUN_004f9de0();
    enemy->unk1278.FUN_005c6668();
    enemy->unk13B0 = 0;
    unk20 = 3.0f;
    enemy->unk04_10 &= ~2;
    enemy->unkCF4->FUN_005e9270(0.0f, false);
    enemy->unkD00->FUN_005ed954(false);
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
    const DmgParam* entry = static_cast<const DmgParam*>(param);
    enemy->vf64(112, 4, 10.0f, 0.0f, 1.0f);
    enemy->unk1194 |= 0x2001;
    uCharaBase* other = enemy->FUN_004f9f58();
    if (other) {
        MtVector3 angle = other->getAngle();
        angle.y += 3.1415927f;
        enemy->FUN_00639878(angle);
    }
    if (entry->unk04) {
        enemy->unk1154 = (enemy->unk1154 & ~2) | 4;
    } else {
        enemy->unk1154 = (enemy->unk1154 & ~4) | 2;
    }
    if ((DAT_008be7f0->FUN_005e2e24() == 0 && (enemy->unk1154 & 4)) ||
        (DAT_008be7f0->FUN_005e2e24() == 1 && (enemy->unk1154 & 2))) {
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
    const Param* entry = static_cast<const Param*>(param);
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
