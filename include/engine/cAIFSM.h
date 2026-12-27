#ifndef ENGINE_C_AI_FSM_H
#define ENGINE_C_AI_FSM_H

#include "engine/cAIConditionTree.h"
#include "engine/cAIObject.h"
#include "engine/cResource.h"

class cAIFSM : public cAIObject {
    MT_CLASS(cAIFSM)

    class Core : public MtObject {
        MT_CLASS(Core)

        // Which member the parameter sets is a guess: the factory leaves it at 0.
        Core(cAIFSM* owner = 0);
        virtual ~Core(); // not written
        virtual void vf10(MtPropertyList* list);

        u32 FUN_00613220();
        void FUN_00613228(u32 status); // not written

        u32 unk04;
        cResource* mpResource;
        bool unk0C;
        bool unk0D;
        bool unk0E;
        u32 unk10;
        u32 unk14;
        u32 unk18;
        u32 unk1C;
        cAIFSM* unk20;
        cAIConditionTree unk24;
        void (MtObject::*unk58)();
        u32 mStatus;
        s32 mIFree[8];
        f32 mFFree[8];
    };

    virtual ~cAIFSM();
    virtual void vf10(MtPropertyList* list);

    u32 FUN_00612414();
    void FUN_0061241c(u32 num);
    MtObject* FUN_0061361c(u32 index);
    void FUN_00613648(MtObject* core, u32 index);

    u32 unk04;
    u32 unk08; // the number of cores
    Core* mCoreList;
    char unk10[8];
    u32 mStatus;
    s32 mIFree[8];
    f32 mFFree[8];
};

#endif
