#ifndef ENGINE_MT_CTR_PHYSICAL_ALLOCATOR_H
#define ENGINE_MT_CTR_PHYSICAL_ALLOCATOR_H

#include "engine/MtAllocator.h"

// Only what is needed of it is declared.
class MtCtrPhysicalAllocator : public MtAllocator {
    MT_CLASS(MtCtrPhysicalAllocator)

    virtual ~MtCtrPhysicalAllocator();
    virtual void* memAlloc(u32 size, u32 align);
    virtual void* memAlloc(u32 size, u32 align, u32 id);
    // The original has zero in the slot of vf28: nothing is known of its body.
    virtual void* vf28(u32, u32, u32, u32);
    virtual void memFree(void* p);
    virtual u32 vf30(void* p);

    char unk4C[0x24];
};

#endif
