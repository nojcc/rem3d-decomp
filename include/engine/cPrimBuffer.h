#ifndef ENGINE_C_PRIM_BUFFER_H
#define ENGINE_C_PRIM_BUFFER_H

#include "engine/cPrimObj.h"

// Probably a part of the vertex memory that primitives are written into.
class cPrimBuffer : public cPrimObj {
    MT_CLASS(cPrimBuffer)

    // One element of the memory, 32 bytes.
    struct Element {
        u32 unk0[8];
    };

    enum Result {
        RESULT_OK = 0,
        RESULT_NOT_STARTED = 17, // probably
    };

    cPrimBuffer();
    virtual ~cPrimBuffer() {
    }
    virtual void vf10(MtPropertyList* list);

    void FUN_001ca380();           // probably: reset
    void FUN_001ca3ec(u32 num);    // probably: asks for num elements
    Result FUN_001ca3a0(u32 used); // probably: takes the elements last asked for

    u32 unk04;      // the elements asked for and not yet taken
    Element* unk08; // where the next ones go
    u32 unk0C;      // the elements left
    u32 unk10;      // the elements taken
    u32 unk14;
};

#endif
