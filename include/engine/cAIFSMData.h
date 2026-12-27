#ifndef ENGINE_C_AI_FSM_DATA_H
#define ENGINE_C_AI_FSM_DATA_H

#include "engine/cAIObject.h"

#include <string.h>

class cAIFSMData : public cAIObject {
    MT_CLASS(cAIFSMData)

    class Core : public MtObject {
        MT_CLASS(Core)

        virtual ~Core();

        char unk04[0x54];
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
