#ifndef ENGINE_C_AI_FSM_NODE_H
#define ENGINE_C_AI_FSM_NODE_H

#include "engine/MtString.h"
#include "engine/cAIFSMLink.h"
#include "engine/cAIFSMNodeProcess.h"
#include "engine/cAIResource.h"

class cAIFSMCluster;

// The names of the members that no property gives are ours.
class cAIFSMNode : public cAIResource {
    MT_CLASS(cAIFSMNode)

    cAIFSMNode() {
        mName.FUN_0066e958("");
        mId = 0;
        mUniqueId = 0;
        mLinkNum = 0;
        mpLinkList = 0;
        mpSubCluster = 0;
        mProcessNum = 0;
        mpProcessList = 0;
        mSetting = 1;
        mUserAttribute = 0;
        unk34 = false;
        mConditionTrainsitionFromAllId = 0;
    }
    virtual ~cAIFSMNode();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // finds the functions of the processes, here and in the clusters below
    virtual void vf1C(); // removed from the original's table; its signature is unknown

    void FUN_0012f0e0(); // deletes the links
    void FUN_0012f164(); // deletes the processes

    cAIFSMLink* FUN_0012f39c(u32 index) {
        return mpLinkList && index < mLinkNum ? mpLinkList[index] : 0;
    }
    void FUN_0012f3b8(cAIFSMLink* link, u32 index);
    u32 FUN_0012ec54();
    void FUN_0012ec78(u32 num);
    cAIFSMNodeProcess* FUN_0012ec5c(u32 index) {
        return mpProcessList && index < mProcessNum ? mpProcessList[index] : 0;
    }
    void FUN_0012ecb8(cAIFSMNodeProcess* process, u32 index);
    u32 FUN_0012ecd0();
    void FUN_0012ecd8(u32 num);

    // Its name is ours.
    u32 getId() const {
        return mId;
    }

    MtString mName;
    u32 mId;
    u32 mUniqueId;
    u32 mOwnerId;
    u32 mLinkNum; // the names of the two counts are ours
    cAIFSMLink** mpLinkList;
    cAIFSMCluster* mpSubCluster;
    u32 mProcessNum;
    cAIFSMNodeProcess** mpProcessList;
    u32 mSetting;
    u32 mUserAttribute;
    u32 mUIPos;
    // Declared as a property whose name is not written here yet.
    bool unk34;
    u32 mConditionTrainsitionFromAllId;
};

#endif
