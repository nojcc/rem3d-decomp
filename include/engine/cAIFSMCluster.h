#ifndef ENGINE_C_AI_FSM_CLUSTER_H
#define ENGINE_C_AI_FSM_CLUSTER_H

#include "engine/cAIFSMNode.h"
#include "engine/cAIResource.h"

class cAIFSMCluster : public cAIResource {
    MT_CLASS(cAIFSMCluster)

    cAIFSMCluster() : mId(0), mInitialStateId(0xffffffff), mNodeNum(0), mpNodeList(0) {
    }
    virtual ~cAIFSMCluster();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C(); // removed from the original's table; its signature is unknown

    void FUN_00201cfc(); // deletes the nodes
    cAIFSMNode* FUN_00201b74(u32 id);

    cAIFSMNode* FUN_00201dc4(u32 index) {
        return mpNodeList && index < mNodeNum ? mpNodeList[index] : 0;
    }
    void FUN_00201de0(cAIFSMNode* node, u32 index);
    u32 FUN_00201b6c();
    void FUN_00201bb4(u32 num);

    u32 mId;
    u32 mInitialStateId;
    u32 mNodeNum; // the name is ours
    cAIFSMNode** mpNodeList;
};

#endif
