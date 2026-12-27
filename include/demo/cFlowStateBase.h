#ifndef DEMO_C_FLOW_STATE_BASE_H
#define DEMO_C_FLOW_STATE_BASE_H

#include "engine/MtObject.h"

namespace app {

class cFlowStateManager;

// Probably one state of a flow that a cFlowStateManager runs.
class cFlowStateBase : public MtObject {
    MT_CLASS(cFlowStateBase)

    virtual ~cFlowStateBase();
    virtual void vf18(cFlowStateManager* manager); // probably sets the state up
    virtual void vf1C(cFlowStateManager* manager); // probably enters it
    virtual void vf20(cFlowStateManager* manager); // probably updates it
    virtual void vf24(cFlowStateManager* manager); // probably leaves it
    virtual void vf28(cFlowStateManager* manager); // probably shuts it down

    bool unk04; // keeps the manager from changing to another state
};

} // namespace app

#endif
