#ifndef ENGINE_C_PRIM_TAG_MANAGER_H
#define ENGINE_C_PRIM_TAG_MANAGER_H

#include "engine/cPrimObj.h"

class cPrim;

// Only what is used is declared.
class cPrimTagManager : public cPrimObj {
    MT_CLASS(cPrimTagManager)

    cPrimTagManager(u32 num);
    virtual ~cPrimTagManager();

    void FUN_0024e34c(cPrim** prims, u32 num);

    char unk04[0x10];
};

#endif
