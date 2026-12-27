// One original file: one static initialiser registers these classes. The file's name is a guess. The
// registrations are not here yet: the initialiser's calls of an empty function are not reproduced yet.
#include "game/cMerceTitleState.h"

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

} // namespace mercs
