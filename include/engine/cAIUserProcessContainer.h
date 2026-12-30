#ifndef ENGINE_C_AI_USER_PROCESS_CONTAINER_H
#define ENGINE_C_AI_USER_PROCESS_CONTAINER_H

#include "engine/MtString.h"
#include "engine/cAIObject.h"

class cAIUserProcess;

class cAIUserProcessContainer : public cAIObject {
    MT_CLASS(cAIUserProcessContainer)

    cAIUserProcessContainer(const char* name = 0);
    virtual ~cAIUserProcessContainer() {
        FUN_0031a370();
    }
    virtual void vf10(MtPropertyList* list);

    MtObject* FUN_0031a160(u32 index);
    void FUN_0031a188(MtObject* entry, u32 index);
    u32 FUN_0031a18c();
    cAIUserProcess* FUN_0031a1b0(const char* name); // not written; probably the entry of that name
    void FUN_0031a20c(u32 num);
    void FUN_0031a370();                 // probably deletes the entries
    void FUN_0031a3a4(const char* name); // not written

    MtString mName;
    cAIUserProcess* mpList;
    u32 unk0C;
    cAIUserProcessContainer* unk10; // the one before it in the service's list
    cAIUserProcessContainer* unk14; // the one after it
};

#endif
