#ifndef ENGINE_MT_CTR_ALLOCATOR_H
#define ENGINE_MT_CTR_ALLOCATOR_H

#include "engine/MtAllocator.h"

// Only what is needed of it is declared.
class MtCtrAllocator : public MtAllocator {
    MT_CLASS(MtCtrAllocator)

    virtual void* memAlloc(u32 size, u32 align);
    virtual void* memAlloc(u32 size, u32 align, u32 id);
    virtual void* vf28(u32, u32, u32, u32) {
        return 0;
    } // removed from the vtable in the image
    virtual void memFree(void* p);
    virtual u32 vf30(void* p);

    char unk4C[0x58];
};

#endif
