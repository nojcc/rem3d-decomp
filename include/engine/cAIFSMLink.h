#ifndef ENGINE_C_AI_FSM_LINK_H
#define ENGINE_C_AI_FSM_LINK_H

#include "engine/MtString.h"
#include "engine/cAIResource.h"

// A link from a node of a state machine to another.
class cAIFSMLink : public cAIResource {
    MT_CLASS(cAIFSMLink)

    cAIFSMLink() : mName(""), mDestinationNodeId(0), mExistCondition(false), mConditionId(0) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // the original's table has this slot; its signature is unknown

    MtString mName;
    u32 mDestinationNodeId;
    bool mExistCondition;
    u32 mConditionId;
};

#endif
