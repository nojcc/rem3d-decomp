#include "game/cPulleyState.h"
#include "game/cActionCommand.h"
#include "game/cCharaStateManager.h"
#include "game/cEventCollision.h"
#include "game/sNetworkManage.h"
#include "game/uObjModel.h"
#include "game/uPlayer.h"
#include "nex/Unk0039b810.h"

namespace mercs {

WaitState::MyDTI WaitState::DTI("WaitState", dtiOf<StateBase>(), sizeof(WaitState), 0, 0, 0, 1);
MoveState::MyDTI MoveState::DTI("MoveState", dtiOf<StateBase>(), sizeof(MoveState), 0, 0, 0, 1);
PulleyMove_NetParam::MyDTI PulleyMove_NetParam::DTI("PulleyMove_NetParam", dtiOf<OM_NetParam>(),
                                                    sizeof(PulleyMove_NetParam), 0, 0, 0, 1);
PlayerPulleyMove::MyDTI PlayerPulleyMove::DTI("PlayerPulleyMove", dtiOf<EventStateBase>(), sizeof(PlayerPulleyMove), 0,
                                              0, 0, 1);

MT_NEW_INSTANCE(WaitState)
MT_NEW_INSTANCE(MoveState)
MT_NEW_INSTANCE(PulleyMove_NetParam)
MT_NEW_INSTANCE(PlayerPulleyMove)

WaitState::~WaitState() {
}

void WaitState::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uObjModel* pulley = static_cast<uObjModel*>(chara);
    pulley->unkD68->putActive(true);
    FUN_005a69d8(pulley);
    pulley->vf64(0, 0, 10.0f, 0.0f, 1.0f);
    cSkipModel* d14 = pulley->mSkipModel.get();
    d14->unk04 = 2;
    d14->FUN_004ebc30();
    d14->unk10 = false;
}

void WaitState::vf24(uCharaBase* chara) {
    uObjModel* pulley = static_cast<uObjModel*>(chara);
    if (pulley->unkD70 == 2) {
        if (FUN_005a5bf4()->FUN_0070d968()) {
            u32 no = sNetworkManage::getInstance()->FUN_005e2e24();
            PulleyMove_NetParam param(no);
            pulley->mStateManager->FUN_00518514(1, 0, &param);
        } else {
            pulley->unkD6C->FUN_0049bebc();
            pulley->mStateManager->FUN_00518514(0, 0, 0);
        }
    }
}

void WaitState::vf28(uCharaBase* chara) {
}

void WaitState::vf2C(uCharaBase* chara) {
    uObjModel* pulley = static_cast<uObjModel*>(chara);
    if (pulley->unkD68->FUN_005eb714(-1) && FUN_005a5bf4()->FUN_0070d894(0)) {
        FUN_005a6fcc(pulley, true);
    } else {
        FUN_005a6fcc(pulley, false);
    }
}

void WaitState::vf30(uCharaBase* chara) {
    uObjModel* pulley = static_cast<uObjModel*>(chara);
    pulley->unkD68->putActive(false);
    if (pulley->unkD70 != 2) {
        FUN_005a69d8(pulley);
    }
}

MoveState::~MoveState() {
}

void MoveState::vf24(uCharaBase* chara) {
    if (FUN_006ffb90() == 2) {
        FUN_0050c948(1);
    }
}

void MoveState::vf28(uCharaBase* chara) {
    if (FUN_006ffbbc() == 1) {
        chara->mStateManager->FUN_00518514(0, 0, 0);
    }
}

void MoveState::vf30(uCharaBase* chara) {
    uObjModel* pulley = static_cast<uObjModel*>(chara);
    if (pulley->unkD70 == 2) {
        pulley->unkD6C->FUN_0049bebc();
    }
}

PulleyMove_NetParam::~PulleyMove_NetParam() {
}

PlayerPulleyMove::~PlayerPulleyMove() {
}

#ifdef NON_MATCHING
// The mode is set one instruction later.
void PlayerPulleyMove::vf18(uCharaBase* chara, u32 arg, const void* param) {
    EventStateBase::vf18(chara, arg, param);
    uPlayer* player = static_cast<uPlayer*>(chara);
    player->mStageAdj->setUnk04(false);
    player->mObjectAdj->FUN_005e9270(false, 0.0f);
    player->vf64(0xe00, 4, 10.0f, 1.0f, 1.0f);
    player->mAttackCollision->FUN_005ed954(true);
    player->FUN_00588f94(11);
    player->mItemPack->FUN_004fed24(false);
    FUN_0050c860(0);
}
#endif

void PlayerPulleyMove::vf28(uCharaBase* chara) {
    switch (FUN_006ffb90()) {
        case 0:
            if (chara->getMotion(0)->getPrevFrame() > 140.0f) {
                chara->mStageAdj->setUnk04(true);
                chara->mStageAdj->putUnk130(true);
                FUN_0050c860(1);
            }
            break;
        case 1:
            if (chara->getMotion(0)->FUN_00719ea0()) {
                FUN_0050c860(2);
            }
            break;
        case 2:
            FUN_0050c860(0);
            FUN_0050c880();
            break;
    }
    EventStateBase::vf28(chara);
}

void PlayerPulleyMove::vf30(uCharaBase* chara) {
    EventStateBase::vf30(chara);
    chara->mObjectAdj->FUN_005e9270(true, 0.0f);
    if (!chara->mStageAdj->unk04) {
        chara->mStageAdj->putUnk130(true);
    }
    chara->mAttackCollision->FUN_005ed954(false);
    static_cast<uPlayer*>(chara)->mItemPack->FUN_004fed24(true);
}

} // namespace mercs
