#ifndef ENGINE_C_AI_USER_PROCESS_CONTAINER_H
#define ENGINE_C_AI_USER_PROCESS_CONTAINER_H

#include "engine/MtString.h"
#include "engine/cAIObject.h"

class cAIUserProcessContainer : public cAIObject {
    MT_CLASS(cAIUserProcessContainer)

    // An entry of the list. Its class is not known, so it has a placeholder name, and only its name and link are
    // known.
    class Unk0031a160 : public MtObject {
      public:
        MtString mName;
        char unk08[0x0C];
        Unk0031a160* mpNext;
    };

    cAIUserProcessContainer(const char* name = 0);
    virtual ~cAIUserProcessContainer() {
        FUN_0031a370();
    }
    virtual void vf10(MtPropertyList* list); // not written

    MtObject* FUN_0031a160(u32 index);
    void FUN_0031a188(MtObject* entry, u32 index);
    u32 FUN_0031a18c();
    Unk0031a160* FUN_0031a1b0(const char* name); // not written; probably the entry of that name
    void FUN_0031a20c(u32 num);
    void FUN_0031a370();                 // probably deletes the entries
    void FUN_0031a3a4(const char* name); // not written

    MtString mName;
    Unk0031a160* mpList;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
};

#endif
