#ifndef ENGINE_C_AI_FSM_DATA_H
#define ENGINE_C_AI_FSM_DATA_H

#include "engine/cAIObject.h"

#include <string.h>

class cAIFSMData : public cAIObject {
    MT_CLASS(cAIFSMData)

    class Cluster : public MtObject {
        MT_CLASS(Cluster)

        Cluster() : mId(0), mNextId(0), mStatus(0) {
        }
        virtual ~Cluster();
        virtual void vf10(MtPropertyList* list);

        u32 mId;
        u32 mNextId;
        u32 mStatus;
    };

    class Core : public MtObject {
        MT_CLASS(Core)

        Core() : mResourceId(0), unk50(0), mpCluster(0) {
            memset(mIFree, 0, sizeof(mIFree));
            memset(mFFree, 0, sizeof(mFFree));
        }
        virtual ~Core();
        virtual void vf10(MtPropertyList* list);

        void FUN_0012e550(MtObject* cluster, u32 index);
        void FUN_0012e724(u32 num);
        bool FUN_0012e728(u32 num);
        MtObject* FUN_006b5d94(u32 index) const;
        u32 FUN_006b5db0() const;

        // Deletes the clusters. The name is ours.
        void clearClusters() {
            if (mpCluster) {
                for (u32 i = 0; i < unk50; i++) {
                    delete mpCluster[i];
                }
                delete[] mpCluster;
            }
            unk50 = 0;
            mpCluster = 0;
        }

        u32 unk04;
        u64 mResourceId;
        s32 mIFree[8];
        f32 mFFree[8];
        u32 unk50; // the number of clusters
        Cluster** mpCluster;
    };

    cAIFSMData() : unk44(0), mpCore(0), unk4C(0), unk50(0) {
        memset(mIFree, 0, sizeof(mIFree));
        memset(mFFree, 0, sizeof(mFFree));
    }
    virtual ~cAIFSMData();
    virtual void vf10(MtPropertyList* list);

    void FUN_0012e358(u32 num);
    bool FUN_0012e35c(u32 num);
    void FUN_0012e9a0(MtObject* core, u32 index);
    u32 FUN_006b5d8c() const;
    MtObject* FUN_006b5f34(u32 index) const;

    // Deletes the cores. The name is ours.
    void clearCores() {
        if (mpCore) {
            for (u32 i = 0; i < unk44; i++) {
                delete mpCore[i];
            }
            delete[] mpCore;
        }
        unk44 = 0;
        mpCore = 0;
    }

    s32 mIFree[8];
    f32 mFFree[8];
    u32 unk44; // the number of cores
    Core** mpCore;
    u32 unk4C;
    void* unk50;
};

#endif
