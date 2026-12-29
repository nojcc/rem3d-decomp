#ifndef ENGINE_UNK_0031B96C_H
#define ENGINE_UNK_0031B96C_H

#include "engine/MtAllocator.h"
#include "engine/MtVector.h"

class Unk001de250;

// Probably a box and what it holds, in an array beside a grid of a collision mesh.
struct Unk0031b96c {
    Unk0031b96c();
    ~Unk0031b96c();

    static void* operator new[](size_t size) throw() {
        return DAT_008ee120[4]->memAlloc(size, 16);
    }
    static void operator delete[](void* p) {
        DAT_008ee120[4]->memFree(p);
    }

    bool FUN_0031b96c(Unk001de250& reader); // loads it

    MtFloat3 unk00;
    u32 unk0C;
    MtFloat3 unk10;
    u32 unk1C;
    u32 unk20;
    char unk24[0x4];
};

#endif
