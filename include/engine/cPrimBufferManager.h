#ifndef ENGINE_C_PRIM_BUFFER_MANAGER_H
#define ENGINE_C_PRIM_BUFFER_MANAGER_H

#include "engine/cPrimObj.h"

// Only what is used is declared.
class cPrimBufferManager : public cPrimObj {
    MT_CLASS(cPrimBufferManager)

    cPrimBufferManager(u32 size0, u32 size1);
    virtual ~cPrimBufferManager();

    // The name is ours.
    void reset() {
        unk1C = 0;
        unk20 = 0;
        unk04 = 0;
        unk08 = 0;
    }

    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24[4];
};

#endif
