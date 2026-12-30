#include "game/PlayerStates.h"
#include "game/sMakeNoiseManager.h"
#include "game/cActionCommand.h"
#include "game/cCharaStateManager.h"
#include "game/cEventCollision.h"
#include "game/sGameCamera.h"
#include "game/sNetworkManage.h"
#include "game/uCameraManage.h"
#include "game/uMajini.h"
#include "game/uLadder.h"
#include "game/uPlayer.h"
#include "nex/Unk0039b810.h"

namespace mercs {

DownState::MyDTI DownState::DTI("DownState", dtiOf<StateBase>(), sizeof(DownState), 0, 0, 0, 1);
LadderMove_NetParam::MyDTI LadderMove_NetParam::DTI("LadderMove_NetParam", dtiOf<OM_NetParam>(),
                                                    sizeof(LadderMove_NetParam), 0, 0, 0, 1);
StandingState::MyDTI StandingState::DTI("StandingState", dtiOf<StateBase>(), sizeof(StandingState), 0, 0, 0, 1);
StandState::MyDTI StandState::DTI("StandState", dtiOf<StateBase>(), sizeof(StandState), 0, 0, 0, 1);
FallState::MyDTI FallState::DTI("FallState", dtiOf<StateBase>(), sizeof(FallState), 0, 0, 0, 1);
PlayerStandLadder::MyDTI PlayerStandLadder::DTI("PlayerStandLadder", dtiOf<EventStateBase>(), sizeof(PlayerStandLadder),
                                                0, 0, 0, 1);
PlayerFallLadder::MyDTI PlayerFallLadder::DTI("PlayerFallLadder", dtiOf<EventStateBase>(), sizeof(PlayerFallLadder), 0,
                                              0, 0, 1);
PlayerClimbLadder::MyDTI PlayerClimbLadder::DTI("PlayerClimbLadder", dtiOf<EventStateBase>(), sizeof(PlayerClimbLadder),
                                                0, 0, 0, 1);
cMajiniStateLadderClimb::MyDTI cMajiniStateLadderClimb::DTI("cMajiniStateLadderClimb", dtiOf<cMajiniStateBase>(),
                                                            sizeof(cMajiniStateLadderClimb), 0, 0, 0, 1);
cMajiniStateLadderStand::MyDTI cMajiniStateLadderStand::DTI("cMajiniStateLadderStand", dtiOf<cMajiniStateBase>(),
                                                            sizeof(cMajiniStateLadderStand), 0, 0, 0, 1);

MT_NEW_INSTANCE(DownState)
MT_NEW_INSTANCE(LadderMove_NetParam)
MT_NEW_INSTANCE(StandingState)
MT_NEW_INSTANCE(StandState)
MT_NEW_INSTANCE(FallState)
MT_NEW_INSTANCE(PlayerStandLadder)
MT_NEW_INSTANCE(PlayerFallLadder)
MT_NEW_INSTANCE(PlayerClimbLadder)
MT_NEW_INSTANCE(cMajiniStateLadderClimb)
MT_NEW_INSTANCE(cMajiniStateLadderStand)

StandState::~StandState() {
}

#ifdef NON_MATCHING
// The constants are held in other registers.
void StandState::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uLadder* ladder = static_cast<uLadder*>(chara);
    chara->vf64(0, 0, 0.0f, 0.0f, 1.0f);
    FUN_005a6980(ladder, true);
    ladder->unkDB4 = 2;
    ladder->unkDA0 = 0;
    ladder->unkDA4 = 0;
    FUN_005a69d8(ladder);
    ladder->unkDBC = 5;
    ladder->unkDC4 = 0;
    cSkipModel* d14 = chara->mSkipModel.get();
    d14->unk04 = 2;
    d14->FUN_004ebc30();
    d14->unk10 = false;
    ladder->unkD68->FUN_005eb6c4(0, false);
    ladder->unkD68->FUN_005eb6c4(1, true);
    ladder->unkD68->FUN_005eb6c4(2, true);
    ladder->unkD68->FUN_005eb6c4(3, false);
    ladder->unkD68->FUN_005eb6c4(4, true);
    ladder->unkD6C->unk8C->FUN_0049ad10(75, true);
    unk50 = true;
}
#endif

void StandState::vf1C(uCharaBase* chara) {
}

void StandState::vf20(uCharaBase* chara) {
}

void StandState::vf28(uCharaBase* chara) {
}

#ifdef NON_MATCHING
// Probably gives the first of the four things hit that will take it the number of the character. The name is ours.
static inline void notifyHit(uLadder* ladder, s32 no) {
    for (s32 i = 0; i < 4; i++) {
        uCharaBase* hit = static_cast<uCharaBase*>(ladder->unkD68->FUN_005e9fa8(no, i));
        if (hit && ladder->FUN_0059f15c(hit->FUN_006fc83c())) {
            static_cast<uMerceEnemy*>(hit)->unk1274 = ladder->unkCBC;
            break;
        }
    }
}

// The image keeps the address of unkD68 in a register through the loop of notifyHit.
void StandState::vf2C(uCharaBase* chara) {
    uLadder* ladder = static_cast<uLadder*>(chara);
    uPlayer* player = FUN_005a5bf4();
    FUN_0059c898(ladder);
    FUN_0059c674(ladder);
    ladder->unkDBC = 5;
    ladder->unkD68->FUN_005eb6e4();
    if (ladder->unkD68->FUN_005eb714(4)) {
        notifyHit(ladder, 4);
    }
    if (ladder->unkDB8) {
        return;
    }
    if (ladder->unkD68->FUN_005eb714(1) && player->FUN_0070d894(0)) {
        if (unk50) {
            ladder->unkD6C->unk8C->FUN_0049ad10(85, true);
            ladder->unkD6C->setUnk0C(265);
            unk50 = false;
        }
        FUN_005a6fcc(ladder, true);
        ladder->unkDBC = 1;
        return;
    }
    FUN_005a6fcc(ladder, false);
    if (ladder->unkD68->FUN_005eb714(2) && player->FUN_0070d894(0)) {
        if (!unk50) {
            ladder->unkD6C->setUnk0C(263);
            ladder->unkD6C->unk8C->FUN_0049ad10(75, true);
            unk50 = true;
        }
        FUN_005a6fcc(ladder, true);
        ladder->unkDBC = 2;
        return;
    }
    FUN_005a6fcc(ladder, false);
}
#endif

void StandState::vf30(uCharaBase* chara) {
    uLadder* ladder = static_cast<uLadder*>(chara);
    if (ladder->unkD70 != 2) {
        FUN_005a69d8(ladder);
    }
}

StandingState::~StandingState() {
}

void StandingState::vf1C(uCharaBase* chara) {
}

void StandingState::vf20(uCharaBase* chara) {
}

#ifdef NON_MATCHING
// The image puts the null third argument in a register before it tests the motion.
void StandingState::vf24(uCharaBase* chara) {
    if (unk50) {
        uCameraManage* object = static_cast<sGameCamera*>(DAT_008be7a8)->unkD8C;
        if (object) {
            object->FUN_005bd1e8(object->unk154);
        }
    }
    if (chara->getMotion(0)->FUN_00719ea0()) {
        chara->mStateManager->FUN_00518514(2, 0, 0);
    }
}
#endif

void StandingState::vf28(uCharaBase* chara) {
}

void StandingState::vf30(uCharaBase* chara) {
    uLadder* ladder = static_cast<uLadder*>(chara);
    ladder->unkDC0 = -1;
    ladder->unkDC4 = 0;
    if (ladder->unkD70 == 2) {
        ladder->unkD6C->FUN_0049bebc();
    }
    if (unk50) {
        uCameraManage* object = static_cast<sGameCamera*>(DAT_008be7a8)->unkD8C;
        if (object && ladder->unkCC0 == 2) {
            object->FUN_005bd1e8(object->unk148);
        }
    }
}

DownState::~DownState() {
}

#ifdef NON_MATCHING
// The mode is set one instruction later.
void DownState::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uLadder* ladder = static_cast<uLadder*>(chara);
    ladder->vf64(1, 0, 0.0f, 0.0f, 1.0f);
    FUN_005a6980(ladder, false);
    ladder->unkDB4 = 0;
    ladder->unkDA0 = 0;
    FUN_005a69d8(ladder);
    ladder->unkDBC = 5;
    ladder->unkDC4 = 0;
    cSkipModel* d14 = ladder->mSkipModel.get();
    d14->unk04 = 2;
    d14->FUN_004ebc30();
    d14->unk10 = false;
    ladder->unkDC0 = -1;
    ladder->unkD68->FUN_005eb6c4(0, true);
    ladder->unkD68->FUN_005eb6c4(1, false);
    ladder->unkD68->FUN_005eb6c4(2, false);
    ladder->unkD68->FUN_005eb6c4(3, true);
    ladder->unkD68->FUN_005eb6c4(4, false);
    ladder->unkD6C->unk8C->FUN_0049ad10(84, true);
}
#endif

void DownState::vf1C(uCharaBase* chara) {
}

void DownState::vf20(uCharaBase* chara) {
}

void DownState::vf24(uCharaBase* chara) {
    uLadder* ladder = static_cast<uLadder*>(chara);
    uPlayer* player = FUN_005a5bf4();
    if (ladder->unkD70 == 2) {
        if (ladder->unkDBC == 0 && player->FUN_0070d894(0)) {
            u32 no = sNetworkManage::getInstance()->FUN_005e2e24();
            LadderMove_NetParam param(no);
            ladder->mStateManager->FUN_00518514(1, 0, &param);
        } else {
            ladder->unkD6C->FUN_0049bebc();
            FUN_005a69d8(ladder);
        }
    }
    if (ladder->unkDC4) {
        LadderMove_NetParam param(-1, 1);
        ladder->mStateManager->FUN_00518514(1, 0, &param);
    }
}

void DownState::vf28(uCharaBase* chara) {
}

#ifdef NON_MATCHING
// The image keeps the address of unkD68 in a register through the loop of notifyHit.
void DownState::vf2C(uCharaBase* chara) {
    uLadder* ladder = static_cast<uLadder*>(chara);
    uPlayer* player = FUN_005a5bf4();
    bool hit = ladder->unkD68->FUN_005eb714(0);
    ladder->unkDBC = 5;
    if (hit && player->FUN_0070d894(0)) {
        FUN_005a6fcc(ladder, true);
        ladder->unkDBC = 0;
    } else {
        FUN_005a6fcc(ladder, false);
    }
    if (ladder->unkD68->FUN_005eb714(3)) {
        notifyHit(ladder, 3);
    }
}
#endif

void DownState::vf30(uCharaBase* chara) {
    uLadder* ladder = static_cast<uLadder*>(chara);
    if (ladder->unkD70 != 2) {
        FUN_005a69d8(ladder);
    }
}

FallState::~FallState() {
}

void FallState::vf1C(uCharaBase* chara) {
}

void FallState::vf20(uCharaBase* chara) {
}

void FallState::vf24(uCharaBase* chara) {
    uCameraManage* object = static_cast<sGameCamera*>(DAT_008be7a8)->unkD8C;
    if (object && object->FUN_005bdbb0() != 1 && object->FUN_005bdbb0() != 2) {
        object->FUN_005be9a4(0, false);
        object->FUN_005bd1e8(object->unk154);
    }
}

#ifdef NON_MATCHING
// The image puts the null third argument in a register before it tests the motion.
void FallState::vf28(uCharaBase* chara) {
    uLadder* ladder = static_cast<uLadder*>(chara);
    cFightCollision* cfc = ladder->mAttackCollision.get();
    switch (unk10) {
        case 0:
            if (ladder->unkD90.FUN_00715d6c()) {
                cfc->FUN_005ed954(true);
                ladder->unkD90.FUN_005f22a8(true, 0.2f);
                unk10 = 1;
            }
            break;
        case 1:
            if (ladder->unkD90.FUN_00715d6c()) {
                cfc->FUN_005ed954(false);
                unk10 = 2;
            }
            break;
    }
    if (chara->getMotion(0)->FUN_00719ea0()) {
        chara->mStateManager->FUN_00518514(0, 0, 0);
    }
}
#endif

void FallState::vf2C(uCharaBase* chara) {
}

PlayerStandLadder::~PlayerStandLadder() {
}

void PlayerStandLadder::vf18(uCharaBase* chara, u32 arg, const void* param) {
    EventStateBase::vf18(chara, arg, param);
    uPlayer* player = static_cast<uPlayer*>(chara);
    player->vf64(0xe04, 4, 10.0f, 0.0f, 1.0f);
    player->mObjectAdj->FUN_005e9270(false, 0.0f);
    FUN_0050c860(0);
}

#ifdef NON_MATCHING
// The image keeps the character in a second register.
// The steps of standing on or falling to a ladder. The name is ours.
static inline void updateLadder(cCharaStateBase* state, uCharaBase* chara) {
    uPlayer* player = static_cast<uPlayer*>(chara);
    switch (state->FUN_006ffb90()) {
        case 0:
            if (!player->FUN_0058322c()) {
                state->FUN_0050c860(1);
            }
            break;
        case 1:
            if (player->getMotion(0)->FUN_00719ea0()) {
                state->FUN_0050c860(2);
            }
            break;
        case 2:
            state->FUN_0050c860(0);
            state->FUN_0050c880();
            break;
    }
}

void PlayerStandLadder::vf28(uCharaBase* chara) {
    updateLadder(this, chara);
    EventStateBase::vf28(chara);
}
#endif

void PlayerStandLadder::vf30(uCharaBase* chara) {
    EventStateBase::vf30(chara);
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
}

PlayerFallLadder::~PlayerFallLadder() {
}

void PlayerFallLadder::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uPlayer* player = static_cast<uPlayer*>(chara);
    EventStateBase::vf18(chara, arg, param);
    if (arg == 0) {
        player->vf64(0xe02, 4, 10.0f, 0.0f, 1.0f);
    } else {
        player->vf64(0xe03, 4, 10.0f, 0.0f, 1.0f);
    }
    FUN_0050c860(0);
    player->mObjectAdj->FUN_005e9270(false, 0.0f);
}

#ifdef NON_MATCHING
// The image keeps the character in a second register.
void PlayerFallLadder::vf28(uCharaBase* chara) {
    updateLadder(this, chara);
    EventStateBase::vf28(chara);
}
#endif

void PlayerFallLadder::vf30(uCharaBase* chara) {
    EventStateBase::vf30(chara);
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
}

PlayerClimbLadder::~PlayerClimbLadder() {
}

#ifdef NON_MATCHING
// The argument is saved later and the zero vector's parts change places.
void PlayerClimbLadder::vf18(uCharaBase* chara, u32 arg, const void* param) {
    EventStateBase::vf18(chara, arg, param);
    uPlayer* player = static_cast<uPlayer*>(chara);
    chara->mStageAdj->setUnk04(false);
    chara->mObjectAdj->FUN_005e9270(false, 0.0f);
    chara->vf64(0xe06, 4, 10.0f, 0.0f, 1.0f);
    chara->mAttackCollision->FUN_005ed954(true);
    player->FUN_00588f94(11);
    FUN_0050c860(1);
    unk1C = arg & 0xff;
    unk20 = arg & 0xff00;
    unk28 = MtVector3(0.0f, 0.0f, 0.0f);
    sMakeNoiseManager::getInstance()->FUN_005a87cc(chara->mPos, true);
}
#endif

#ifdef NON_MATCHING
// Two instructions short.
void PlayerClimbLadder::vf28(uCharaBase* chara) {
    uPlayer* player = static_cast<uPlayer*>(chara);
    switch (FUN_006ffb90()) {
        case 0:
            if (!player->FUN_0058322c()) {
                FUN_0050c860(1);
            }
            break;
        case 1:
            if (player->getMotion(0)->FUN_00719ea0()) {
                player->vf64(0xe07, 4, 10.0f, 0.0f, 1.0f);
                FUN_0050c860(2);
            }
            break;
        case 2:
            if (player->getMotion(0)->FUN_00719ea0()) {
                if (unk20 == 0x100) {
                    player->vf64(0xe07, 4, 10.0f, 0.0f, 1.0f);
                    FUN_0050c860(3);
                } else {
                    if (unk1C == 0) {
                        player->vf64(0xe09, 4, 10.0f, 0.0f, 1.0f);
                    } else {
                        player->vf64(0xe08, 4, 10.0f, 0.0f, 1.0f);
                    }
                    unk28 = player->mPos;
                    FUN_0050c860(4);
                }
            }
            break;
        case 3:
            if (player->getMotion(0)->FUN_00719ea0()) {
                if (unk1C == 0) {
                    player->vf64(0xe09, 4, 10.0f, 0.0f, 1.0f);
                } else {
                    player->vf64(0xe08, 4, 10.0f, 0.0f, 1.0f);
                }
                unk28 = player->mPos;
                FUN_0050c860(4);
            }
            break;
        case 4:
            if (unk1C) {
                MtVector3 pos(0.0f, 0.0f, 0.0f);
                if (FUN_0059d894(player, &pos)) {
                    f32 y = player->mPos.y;
                    if (pos.y <= y) {
                        y = pos.y;
                    }
                    player->mPos.y = y;
                    player->mPos.pad = 0.0f;
                }
            }
            if (player->getMotion(0)->FUN_00719ea0()) {
                FUN_0050c880();
                FUN_0050c860(0);
            }
            break;
    }
    EventStateBase::vf28(chara);
}
#endif

#ifdef NON_MATCHING
// One instruction long.
void PlayerClimbLadder::vf30(uCharaBase* chara) {
    EventStateBase::vf30(chara);
    if (!chara->mStageAdj->unk04) {
        chara->mStageAdj->setUnk130(true);
    }
    chara->mStageAdj->setUnk04(true);
    chara->mStageAdj->setUnk130(true);
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
    chara->mAttackCollision->FUN_005ed954(false);
    MtVector3 pos(0.0f, 0.0f, 0.0f);
    f32 x = chara->mPos.x;
    f32 z = chara->mPos.z;
    if (FUN_0059d894(chara, &pos)) {
        chara->mPos = MtVector3(x, pos.y, z);
    }
}
#endif

LadderMove_NetParam::~LadderMove_NetParam() {
}

cMajiniStateLadderClimb::~cMajiniStateLadderClimb() {
}

void cMajiniStateLadderClimb::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uMajini* majini = static_cast<uMajini*>(chara);
    majini->vf64(0xe06, 4, 10.0f, 0.0f, 1.0f);
    chara->mStageAdj->putUnk71(true);
    chara->mStageAdj->putUnk70(false);
    chara->mStageAdj->setUnk04(false);
    chara->mStageAdj->putUnk130(true);
    chara->mObjectAdj->FUN_005e9270(false, 0.0f);
    majini->unk1410 |= 0x8000;
    unk10 = majini->mScale;
    majini->mScale = MtVector3(1.0f, 1.0f, 1.0f);
    unk24 = arg & 0xff;
    unk28 = arg & 0xff00;
    FUN_0050c860(0);
    unk30 = MtVector3(0.0f, 0.0f, 0.0f);
}

void cMajiniStateLadderClimb::vf24(uCharaBase* chara) {
    if (FUN_006ffb90() == 7) {
        if (chara->mVitality > 0.0f) {
            static_cast<uMajini*>(chara)->vfDC(1, 0);
        } else {
            static_cast<uMajini*>(chara)->vfDC(86, 0);
        }
    }
}

void cMajiniStateLadderClimb::vf28(uCharaBase* chara) {
    if (chara->getMotion(0)->mState & 4) {
        FUN_0050c860(FUN_006ffb90() + 1);
    }
}

void cMajiniStateLadderClimb::vf30(uCharaBase* chara) {
    uMajini* majini = static_cast<uMajini*>(chara);
    chara->mStageAdj->putUnk71(false);
    chara->mStageAdj->putUnk70(true);
    chara->mStageAdj->setUnk04(true);
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
    majini->unk1410 &= ~0x8000;
    chara->mScale = unk10;
    majini->unk1274 = 0xffffffff;
}

cMajiniStateLadderStand::~cMajiniStateLadderStand() {
}

#ifdef NON_MATCHING
// The original stores unk04 here instead of calling setUnk04, and two loads and two stores are in another order.
void cMajiniStateLadderStand::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uMajini* majini = static_cast<uMajini*>(chara);
    chara->unkCB0.set(1);
    majini->vf64(0xe05, 4, 10.0f, 0.0f, 1.0f);
    chara->mStageAdj->putUnk71(true);
    chara->mStageAdj->putUnk70(false);
    chara->mStageAdj->setUnk04(false);
    chara->mStageAdj->unk130 = true;
    chara->mObjectAdj->FUN_005e9270(false, 0.0f);
    majini->unk1410 |= 0x4000;
    unk10 = majini->mScale;
    majini->mScale = MtVector3(1.0f, 1.0f, 1.0f);
    FUN_0050c860(0);
}
#endif

void cMajiniStateLadderStand::vf24(uCharaBase* chara) {
    if (FUN_006ffb90() == 1) {
        if (chara->mVitality > 0.0f) {
            static_cast<uMajini*>(chara)->vfDC(1, 0);
        } else {
            static_cast<uMajini*>(chara)->vfDC(86, 0);
        }
    }
}

void cMajiniStateLadderStand::vf28(uCharaBase* chara) {
    if (chara->getMotion(0)->mState & 4) {
        FUN_0050c860(FUN_006ffb90() + 1);
    }
}

void cMajiniStateLadderStand::vf2C(uCharaBase* chara) {
}

#ifdef NON_MATCHING
// The original stores unk04 here instead of calling setUnk04.
void cMajiniStateLadderStand::vf30(uCharaBase* chara) {
    uMajini* majini = static_cast<uMajini*>(chara);
    chara->mStageAdj->putUnk71(false);
    chara->mStageAdj->putUnk70(true);
    chara->mStageAdj->setUnk04(true);
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
    majini->unk1410 &= ~0x4000;
    chara->mScale = unk10;
    chara->unkCB0.reset(1);
}
#endif

} // namespace mercs
