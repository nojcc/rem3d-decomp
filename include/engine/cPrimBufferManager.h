#ifndef ENGINE_C_PRIM_BUFFER_MANAGER_H
#define ENGINE_C_PRIM_BUFFER_MANAGER_H

#include "engine/cPrimObj.h"

// Probably owns the vertex memory of the primitives.
class cPrimBufferManager : public cPrimObj {
    MT_CLASS(cPrimBufferManager)

    cPrimBufferManager() {
    }
    cPrimBufferManager(u32 size0, u32 size1);
    virtual ~cPrimBufferManager() {
    }
    virtual void vf10(MtPropertyList* list);

    // The name is ours.
    void reset() {
        unk1C = 0;
        unk20 = 0;
        unk04 = 0;
        unk08 = 0;
    }

    u32 unk04;
    u32 unk08;
    u32 unk0C; // the constructor's first size
    u32 unk10; // the constructor's second size
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
};

#endif
