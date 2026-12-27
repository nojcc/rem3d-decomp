#include "game/cMerceChainSawState.h"
#include "engine/sMain.h"
#include "game/uMerceChainSaw.h"

namespace mercs {

MtObject* cMerceChainSawState::MyDTI::newInstance() const {
    return 0;
}
MT_NEW_INSTANCE(cMerceChainSawStateWait)
MT_NEW_INSTANCE(cMerceChainSawStateWalk)
MT_NEW_INSTANCE(cMerceChainSawStateTurn)
MT_NEW_INSTANCE(cMerceChainSawStateGetUp)

cMerceChainSawStateWait::~cMerceChainSawStateWait() {
}

// Frames of the game's time in seconds. The name is ours.
static inline f32 toSeconds(f32 frames) {
    return frames * (1.0f / sMain::getInstance()->mFps);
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
    if (enemy->getMotion(0)->mState & 4) {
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
    if (enemy->getMotion(0)->mState & 4) {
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
// The original forms the address 0x278 into the character and reads the motion's state from it.
void cMerceChainSawStateGetUp::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->unk1194 |= 0x100;
    if (enemy->getMotion(0)->mState & 4) {
        enemy->unk1150 = 1;
    }
}
#endif

} // namespace mercs
