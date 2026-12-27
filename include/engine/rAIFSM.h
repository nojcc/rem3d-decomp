#ifndef ENGINE_R_AI_FSM_H
#define ENGINE_R_AI_FSM_H

#include "engine/MtString.h"
#include "engine/cAIFSMCluster.h"
#include "engine/cResource.h"

// A state machine loaded from a file.
class rAIFSM : public cResource {
    MT_CLASS(rAIFSM)

    rAIFSM() {
        mAttr = 0x12;
        mOwnerObjectName.FUN_0066e958("");
        mpRootCluster = 0;
        mpConditionTree = 0;
        mFSMAttribute = 0;
    }
    virtual ~rAIFSM();
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const;
    virtual bool vf2C(MtStream& stream);
    virtual void vf40(); // called once the resource has been read

    // The depth of the deepest cluster under cluster, itself included.
    void FUN_00614078(cAIFSMCluster* cluster, u32* depth);
    u32 FUN_00614100(); // the same for the whole machine

    MtString mOwnerObjectName;
    cAIFSMCluster* mpRootCluster;
    cResource* mpConditionTree;
    u32 mFSMAttribute;
};

#endif
