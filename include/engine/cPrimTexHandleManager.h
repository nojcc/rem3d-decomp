#ifndef ENGINE_C_PRIM_TEX_HANDLE_MANAGER_H
#define ENGINE_C_PRIM_TEX_HANDLE_MANAGER_H

#include "engine/cPrimObj.h"

// Only what is used is declared.
class cPrimTexHandleManager : public cPrimObj {
    MT_CLASS(cPrimTexHandleManager)

    cPrimTexHandleManager(u32 num);
    virtual ~cPrimTexHandleManager();

    // The name is ours.
    void set0C(u32 value) {
        unk0C = value;
    }

    void* unk04;
    u32 unk08; // the number of handles
    u32 unk0C;
};

#endif
