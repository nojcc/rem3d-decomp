#ifndef ENGINE_C_AI_FSM_H
#define ENGINE_C_AI_FSM_H

#include "engine/cAIConditionTree.h"
#include "engine/cAIObject.h"
#include "engine/cAIUserProcessContainer.h"
#include "engine/rAIFSM.h"

class cAIFSM : public cAIObject {
    MT_CLASS(cAIFSM)

    class Core : public MtObject {
        MT_CLASS(Core)

        // What one cluster is doing. The names of the members are not known.
        class ClusterInfo : public cAIObject {
            MT_CLASS(ClusterInfo)

            ClusterInfo() : unk04(0), unk08(0), unk0C(0), unk10(false), unk11(false), unk14(0), unk18(-1.0f), unk1C(0) {
            }

            static void* operator new[](size_t size) throw() {
                return DTI.getAllocator()->memAlloc(size, 16, DTI.mID);
            }
            static void operator delete[](void* p) {
                DTI.getAllocator()->memFree(p);
            }

            cAIFSMCluster* unk04;
            cAIFSMNode* unk08;
            cAIFSMNode* unk0C; // the node to move to
            bool unk10;
            bool unk11;
            u32 unk14;
            f32 unk18; // counts down while unk14 is set
            u32 unk1C;
        };

        // Which member the parameter sets is a guess: every core's factory and array leave it at 0.
        Core(cAIFSM* owner = 0);
        virtual ~Core(); // not written
        virtual void vf10(MtPropertyList* list);

        static void operator delete[](void* p) {
            DTI.getAllocator()->memFree(p);
        }

        void FUN_00612b98(); // one step of the machine
        // The names of these three are ours. They are inlined wherever they are used.
        void run(ClusterInfo* info, cAIUserProcess* cAIFSMNodeProcess::* entry);
        cAIFSMNode* follow(cAIFSMCluster* cluster, cAIFSMNode* node);
        void findNext(ClusterInfo* info);
        // Enters a cluster and the clusters under its initial node.
        bool FUN_00612778(cAIFSMCluster* cluster);
        void FUN_00612840(rAIFSM* resource); // changes the machine
        u32 FUN_00613220();
        void FUN_00613228(u32 status);

        u32 unk04;
        rAIFSM* mpResource;
        bool unk0C;
        bool unk0D;
        bool unk0E;
        u32 unk10;
        ClusterInfo* mpClusterInfo;
        u32 unk18;
        ClusterInfo* unk1C;
        cAIFSM* unk20;
        cAIConditionTree unk24;
        void (MtObject::*unk58)();
        u32 mStatus;
        s32 mIFree[8];
        f32 mFFree[8];
    };

    cAIFSM(); // not written
    virtual ~cAIFSM();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C(u32 index);
    virtual void vf20();
    virtual void vf24(Core* core);
    virtual void vf28(Core* core);

    // Restarts one core, or every one, at its machine's root.
    void FUN_00613450(u32 index);
    void FUN_006134ac();
    bool FUN_00613514(MtObject* object, rAIFSM* resource, u32 index, u32 status);

    // Its name is ours.
    void clearCores() {
        if (mCoreList) {
            delete[] mCoreList;
        }
        unk08 = 0;
        mCoreList = 0;
    }

    u32 FUN_00612414();
    void FUN_0061241c(u32 num);
    cResource* FUN_00612420(u32 index);
    MtObject* FUN_0061361c(u32 index);
    void FUN_00613648(MtObject* core, u32 index);

    MtObject* unk04; // what the processes are run on
    u32 unk08;       // the number of cores
    Core* mCoreList;
    Core* unk10; // the core that vf20 is at
    f32 unk14;
    u32 mStatus;
    s32 mIFree[8];
    f32 mFFree[8];
};

class cAIFSMProcessContainer : public cAIUserProcessContainer {
    MT_CLASS(cAIFSMProcessContainer)
};

#endif
