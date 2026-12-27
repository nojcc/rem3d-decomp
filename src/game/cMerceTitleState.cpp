// One original file: one static initialiser registers these classes. The file's name is a guess. The
// registrations are not here yet: the initialiser's calls of an empty function are not reproduced yet.
#include "game/cMerceTitleState.h"

#include "engine/rArchive.h"
#include "engine/sPad.h"
#include "engine/sResource.h"
#include "engine/sUnit.h"
#include "game/Unk008ab6e8.h"
#include "engine/nDrawResource.h"
#include "game/Unk004e9718.h"
#include "game/Unk005ab960.h"
#include "engine/sArea.h"
#include "game/aMerceMain.h"
#include "game/aReboot.h"
#include "game/cFlowStateManager.h"

extern template class MtSingleton<mercs::Unk004e9718>;
extern template class MtSingleton<mercs::Unk005ab960>;

namespace mercs {

MT_NEW_INSTANCE(cMerceTitleInitState)
MT_NEW_INSTANCE(cMerceTitleMainState)
MT_NEW_INSTANCE(cMerceTitleFinalState)
MT_NEW_INSTANCE(cMerceTitleSystemCheckState)
MT_NEW_INSTANCE(cMerceTitleCapcomLogoState)
MT_NEW_INSTANCE(cMerceTitleGoreWarningState)
MT_NEW_INSTANCE(cMerceTitlePressStartState)
MT_NEW_INSTANCE(cMerceTitleDemoState)
MT_NEW_INSTANCE(cMerceTitleMainMenuState)
MT_NEW_INSTANCE(cMerceTitleSpecialState)
MT_NEW_INSTANCE(cMerceTitleOptionMainState)
MT_NEW_INSTANCE(cMerceTitleDummyState)

void cMerceTitleInitState::vf1C(cFlowStateManager* manager) {
    cInitFlowStateBase::vf1C(manager);
}

void cMerceTitleInitState::vf20(cFlowStateManager* manager) {
    cInitFlowStateBase::vf20(manager);
}

// The original tests a copy of the pointer before it reads it again.
#ifdef NON_MATCHING
void cMerceTitleInitState::vf24(cFlowStateManager* manager) {
    cInitFlowStateBase::vf24(manager);
    if (Unk004e9718* fade = Unk004e9718::getInstance()) {
        Unk004e9718::getInstance()->FUN_004e9718(2, 0.0f);
    }
}
#endif

void cMerceTitleMainState::vf1C(cFlowStateManager* manager) {
    cFlowStateBase::vf1C(manager);
}

void cMerceTitleMainState::vf24(cFlowStateManager* manager) {
    cFlowStateBase::vf24(manager);
}

void cMerceTitleFinalState::vf24(cFlowStateManager* manager) {
    cFlowStateBase::vf24(manager);
}

void cMerceTitleSpecialState::vf1C(cFlowStateManager* manager) {
    cFlowStateBase::vf1C(manager);
}

void cMerceTitleSpecialState::vf24(cFlowStateManager* manager) {
    cFlowStateBase::vf24(manager);
}

void cMerceTitleMainMenuState::vf1C(cFlowStateManager* manager) {
    cFlowStateBase::vf1C(manager);
    if (manager->unk24 == 6) {
        unk08 = 0;
    }
}

void cMerceTitleMainMenuState::vf20(cFlowStateManager* manager) {
    cFlowStateBase::vf20(manager);
}

void cMerceTitleMainMenuState::vf24(cFlowStateManager* manager) {
    cFlowStateBase::vf24(manager);
}

void cMerceTitleGoreWarningState::vf1C(cFlowStateManager* manager) {
    cFlowStateBase::vf1C(manager);
    unk08 = 0.0f;
}

void cMerceTitleGoreWarningState::vf20(cFlowStateManager* manager) {
    cFlowStateBase::vf20(manager);
}

void cMerceTitleGoreWarningState::vf24(cFlowStateManager* manager) {
    cFlowStateBase::vf24(manager);
}

void cMerceTitleSystemCheckState::vf1C(cFlowStateManager* manager) {
    cFlowStateBase::vf1C(manager);
    unk08 = 0.0f;
}

void cMerceTitleSystemCheckState::vf20(cFlowStateManager* manager) {
    cFlowStateBase::vf20(manager);
    manager->FUN_004e4200();
}

void cMerceTitleSystemCheckState::vf24(cFlowStateManager* manager) {
    cFlowStateBase::vf24(manager);
}

// The flag's clearing, looked up among the game's flags, is not written yet.
#ifdef NON_MATCHING
void cMerceTitlePressStartState::vf1C(cFlowStateManager* manager) {
    cFlowStateBase::vf1C(manager);
    unk08 = 0.0f;
    sLtRender::getInstance()->mEditSettings.mULCDEnable = true;
}
#endif

void cMerceTitlePressStartState::vf20(cFlowStateManager* manager) {
    cFlowStateBase::vf20(manager);
}

void cMerceTitleFinalState::vf1C(cFlowStateManager* manager) {
    cFlowStateBase::vf1C(manager);
    Unk005ab960::getInstance()->FUN_005ab7fc(2);
}

void cMerceTitleFinalState::vf20(cFlowStateManager* manager) {
    cFlowStateBase::vf20(manager);
    sArea::getInstance()->vf2C(&aMerceMain::DTI);
}

void cMerceTitleSpecialState::vf20(cFlowStateManager* manager) {
    cFlowStateBase::vf20(manager);
    sArea::getInstance()->vf2C(&aReboot::DTI);
}

// The original reaches its member of the renderer in one load; through the renderer's settings ours takes two steps.
#ifdef NON_MATCHING
void cMerceTitlePressStartState::vf24(cFlowStateManager* manager) {
    if (sLtRender::getInstance()) {
        sLtRender::getInstance()->mEditSettings.mULCDEnable = false;
    }
    cFlowStateBase::vf24(manager);
}
#endif

void cMerceTitleCapcomLogoState::vf28(cFlowStateManager* manager) {
    if (unk10) {
        unk10->FUN_00697960();
        unk10 = 0;
    }
    if (unk18) {
        unk18->FUN_00697960();
        unk18 = 0;
    }
    if (unk08) {
        unk08->FUN_00697960();
        unk08 = 0;
    }
}

// As above: the original tests a copy of the pointer.
#ifdef NON_MATCHING
void cMerceTitleCapcomLogoState::vf24(cFlowStateManager* manager) {
    cFlowStateBase::vf24(manager);
    if (unk0C) {
        unk0C->unk04_10 &= ~8;
        unk0C->vf3C();
        unk0C = 0;
    }
    if (unk14) {
        unk14->unk04_10 &= ~8;
        unk14->vf3C();
        unk14 = 0;
    }
    if (unk08) {
        unk08->FUN_00697960();
        unk08 = 0;
    }
    if (Unk004e9718::getInstance()) {
        Unk004e9718::getInstance()->FUN_004e9770(2, 0.0f);
    }
}
#endif

cMerceTitleOptionMainState::~cMerceTitleOptionMainState() {
    if (unk0C) {
        unk0C->vf3C();
    }
    if (unk10) {
        unk10->vf3C();
        unk10 = 0;
    }
}

void cMerceTitleOptionMainState::vf24(cFlowStateManager* manager) {
    cFlowStateBase::vf24(manager);
    if (unk0C) {
        unk0C->vf3C();
        unk0C = 0;
    }
}

void cMerceTitleCapcomLogoState::vf18(cFlowStateManager* manager) {
    unk08 = sResource::mpInstance->vf30(rArchive::DTI, "archive\\gui\\capcomlogo", 1);
    unk10 = static_cast<rScheduler*>(sResource::mpInstance->vf30(rScheduler::DTI, "id_merce\\20_title\\CAPCOMlogo", 1));
    unk18 = static_cast<rScheduler*>(sResource::mpInstance->vf30(rScheduler::DTI, "id_merce\\20_title\\warning", 1));
}

// As above: the renderer's flag takes two steps.
#ifdef NON_MATCHING
void cMerceTitleCapcomLogoState::vf1C(cFlowStateManager* manager) {
    cFlowStateBase::vf1C(manager);
    unk0C = new (16) uScheduler;
    unk0C->FUN_0018b2bc(unk10);
    unk0C->unk3C = 2.0f;
    unk0C->FUN_0018b35c(0);
    unk0C->unk41 = 0;
    sUnit::mpInstance->FUN_0060abd4(0, unk0C, 0);
    sLtRender::getInstance()->mEditSettings.mULCDEnable = true;
    unk14 = new (16) uScheduler;
    unk1C = 0;
    unk20 = 0.0f;
    Unk004e9718::getInstance()->FUN_004e9718(2, 0.0f);
}
#endif

// The original reaches the renderer's flag in one load; through the renderer's settings ours takes two steps.
#ifdef NON_MATCHING
void cMerceTitleDemoState::vf1C(cFlowStateManager* manager) {
    cFlowStateBase::vf1C(manager);
    unk08 = 0;
    DAT_008ab6e8->unk5C.FUN_005a8438();
    sLtRender::getInstance()->mEditSettings.mULCDEnable = true;
}
#endif

void cMerceTitleDemoState::vf20(cFlowStateManager* manager) {
    cFlowStateBase::vf20(manager);
    switch (unk08) {
        case 0:
            if (DAT_008ab6e8->unk5C.FUN_00711108()) {
                unk08++;
                Unk004e9718::getInstance()->FUN_004e9718(2, 0.5f);
                DAT_008ab6e8->unk5C.FUN_005a82c0("movie\\m0d_us");
            }
            break;
        case 1: {
            DAT_008ab6e8->unk5C.FUN_005a8274();
            sPad* pad = sPad::mpInstance;
            u32 trg = pad->mPad[0].mState.Trg;
            if ((trg & (pad->mDecideButton | pad->mCancelButton | 0x1000000 | 8)) ||
                DAT_008ab6e8->unk5C.FUN_00711108()) {
                unk08++;
                Unk004e9718::getInstance()->FUN_004e9770(2, 0.5f);
            }
            break;
        }
        case 2:
            if (Unk004e9718::getInstance()->FUN_006fc168(2)) {
                unk08++;
            }
            break;
        case 3:
            manager->FUN_004e422c(6);
            break;
    }
}

// The original compares the fade pointer with a zero it keeps in a register.
#ifdef NON_MATCHING
void cMerceTitleDemoState::vf24(cFlowStateManager* manager) {
    cFlowStateBase::vf24(manager);
    if (sLtRender::getInstance()) {
        sLtRender::getInstance()->mEditSettings.mULCDEnable = false;
    }
    if (DAT_008ab6e8) {
        DAT_008ab6e8->unk5C.FUN_005a8438();
    }
    if (Unk004e9718::getInstance()) {
        Unk004e9718::getInstance()->FUN_004e9770(2, 0.0f);
    }
}
#endif

} // namespace mercs
