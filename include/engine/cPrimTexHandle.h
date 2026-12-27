#ifndef ENGINE_C_PRIM_TEX_HANDLE_H
#define ENGINE_C_PRIM_TEX_HANDLE_H

#include "engine/cPrimObj.h"

// Probably one texture in use by the primitives.
class cPrimTexHandle : public cPrimObj {
    MT_CLASS(cPrimTexHandle)

    cPrimTexHandle();
    virtual ~cPrimTexHandle();

    // The name is ours.
    void clear() {
        unk04 = 0;
        unk08 = 0;
        unk0C = 0;
        unk10 = 0;
    }

    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
};

#endif
