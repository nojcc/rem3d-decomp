#ifndef ENGINE_C_PRIM_TEX_HANDLE_MANAGER_H
#define ENGINE_C_PRIM_TEX_HANDLE_MANAGER_H

#include "engine/cPrimObj.h"

// Probably owns the texture handles.
class cPrimTexHandleManager : public cPrimObj {
    MT_CLASS(cPrimTexHandleManager)

    // Eight bytes for each texture.
    struct Entry {
        u32 unk0;
        u32 unk4;
    };

    cPrimTexHandleManager(u32 textureMax = 0x401);
    virtual ~cPrimTexHandleManager();
    virtual void vf10(MtPropertyList* list);

    // The name is ours.
    void set0C(u32 value) {
        unk0C = value;
    }

    Entry* unk04;
    u32 mTextureMax;
    u32 unk0C; // probably the number of entries in use
};

#endif
