#ifndef GAME_C_MERCE_TITLE_STATE_H
#define GAME_C_MERCE_TITLE_STATE_H

#include "engine/cResource.h"
#include "engine/cUnit.h"
#include "engine/rScheduler.h"
#include "engine/uScheduler.h"
#include "game/cInitFlowStateBase.h"

namespace mercs {

// The states of the title screen's flow.
class cMerceTitleInitState : public cInitFlowStateBase {
    MT_CLASS(cMerceTitleInitState)

    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);
};

class cMerceTitleMainState : public cFlowStateBase {
    MT_CLASS(cMerceTitleMainState)

    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);
};

class cMerceTitleFinalState : public cFlowStateBase {
    MT_CLASS(cMerceTitleFinalState)

    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);
};

class cMerceTitleSystemCheckState : public cFlowStateBase {
    MT_CLASS(cMerceTitleSystemCheckState)

    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);

    f32 unk08;
};

class cMerceTitleCapcomLogoState : public cFlowStateBase {
    MT_CLASS(cMerceTitleCapcomLogoState)

    cMerceTitleCapcomLogoState() : unk08(0), unk0C(0), unk10(0), unk14(0), unk18(0), unk1C(0), unk20(0.0f) {
    }
    virtual void vf18(cFlowStateManager* manager);
    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);
    virtual void vf28(cFlowStateManager* manager);

    cResource* unk08;
    uScheduler* unk0C;
    rScheduler* unk10;
    uScheduler* unk14;
    rScheduler* unk18;
    u32 unk1C;
    f32 unk20;
};

class cMerceTitleGoreWarningState : public cFlowStateBase {
    MT_CLASS(cMerceTitleGoreWarningState)

    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);

    f32 unk08;
};

class cMerceTitlePressStartState : public cFlowStateBase {
    MT_CLASS(cMerceTitlePressStartState)

    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);

    f32 unk08;
};

class cMerceTitleDemoState : public cFlowStateBase {
    MT_CLASS(cMerceTitleDemoState)

    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);

    s32 unk08; // Probably which step it is at
};

class cMerceTitleMainMenuState : public cFlowStateBase {
    MT_CLASS(cMerceTitleMainMenuState)

    cMerceTitleMainMenuState() : unk08(0) {
    }
    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);

    u32 unk08;
};

class cMerceTitleSpecialState : public cFlowStateBase {
    MT_CLASS(cMerceTitleSpecialState)

    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);
};

class cMerceTitleOptionMainState : public cFlowStateBase {
    MT_CLASS(cMerceTitleOptionMainState)

    cMerceTitleOptionMainState() : unk08(0), unk0C(0), unk10(0) {
    }
    virtual ~cMerceTitleOptionMainState();
    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);

    u32 unk08;
    cUnit* unk0C;
    cUnit* unk10;
};

class cMerceTitleDummyState : public cFlowStateBase {
    MT_CLASS(cMerceTitleDummyState)
};

} // namespace mercs

#endif
