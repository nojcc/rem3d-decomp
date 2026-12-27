#ifndef GAME_C_INIT_FLOW_STATE_BASE_H
#define GAME_C_INIT_FLOW_STATE_BASE_H

#include "game/cFlowStateBase.h"

namespace mercs {

// The first state of a flow. Its own file is not built yet.
class cInitFlowStateBase : public cFlowStateBase {
    MT_CLASS(cInitFlowStateBase)

    cInitFlowStateBase();
    virtual ~cInitFlowStateBase();
    virtual void vf1C(cFlowStateManager* manager);
    virtual void vf20(cFlowStateManager* manager);
    virtual void vf24(cFlowStateManager* manager);

    f32 unk08; // Probably a time
};

} // namespace mercs

#endif
