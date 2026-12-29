#ifndef ENGINE_MT_ALLOCATORS_H
#define ENGINE_MT_ALLOCATORS_H

// The engine's allocators, in the order they are declared in: their registrations lie in that order.
#include "engine/MtAllocator.h"

// Allocates from the C library's heap. Before each block it keeps the block's address and size.
class MtDefaultAllocator : public MtAllocator {
    MT_CLASS(MtDefaultAllocator)

    // What precedes a block. The names are ours.
    struct Header {
        static Header* of(void* p) {
            return static_cast<Header*>(p) - 1;
        }

        u8* mpRaw; // what malloc returned
        u32 mSize;
    };

    virtual void* memAlloc(u32 size, u32 align);
    virtual void* memAlloc(u32 size, u32 align, u32 id);
    virtual void* vf28(u32 size, u32 align, u32 id, u32 flags);
    virtual void memFree(void* p);
    virtual u32 vf30(void* p);
};

// A heap in an area of its own. The names of the members that no property gives are ours.
class MtHeapAllocator : public MtAllocator {
    MT_CLASS(MtHeapAllocator)

    virtual ~MtHeapAllocator();
    virtual void vf10(MtPropertyList* list);
    virtual void* memAlloc(u32 size, u32 align);
    virtual void* memAlloc(u32 size, u32 align, u32 id);
    // The original has zero in the slot of vf28: nothing is known of its body.
    virtual void* vf28(u32, u32, u32, u32);
    virtual void memFree(void* p);
    virtual u32 vf30(void* p);

    // The heap's own record, at the start of its area. The names of the members are ours.
    struct Area {
        char unk00[0x1c];
        u32 mCalledNo;
    };
    // What precedes a block: the blocks next to it, the free blocks next to it in the list of them and its sizes, in
    // units of 16 bytes and, for what was not asked for, in bytes. The names are ours.
    struct Block {
        Block* mpPrev;
        Block* mpNext;
        Block* mpPrevFree;
        Block* mpNextFree;
        u32 mUnits;
        u32 mFreeUnits; // behind the block
        u32 mOffset : 16;
        u32 mSlack : 16;
        u32 unk1C;
    };

    Area* mpArea;
    // The free blocks, in one chain: the list of the sizes from 2 to the power of i units on starts behind entry i and
    // ends at entry i + 1.
    Block mFreeList[18];
    u32 mRealSize;
    u32 mBreakNo;
};

// Hands out blocks of one size. The names of the members that no property gives are ours.
class MtBlockAllocator : public MtAllocator {
    MT_CLASS(MtBlockAllocator)

    virtual ~MtBlockAllocator();
    virtual void vf10(MtPropertyList* list);
    virtual void* memAlloc(u32 size, u32 align);
    virtual void* memAlloc(u32 size, u32 align, u32 id);
    // The original has zero in the slot of vf28: nothing is known of its body.
    virtual void* vf28(u32, u32, u32, u32);
    virtual void memFree(void* p);
    virtual u32 vf30(void* p);
    virtual void vf34(); // arguments not known

    void* mpArea;
    u32 mBlockSize;
    u32 mBlockNum;
    u32 mEmptyPt; // how many of mpEmpty hold a block
    void** mpEmpty;
};

// Another heap in an area of its own.
class MtVirtualAllocator : public MtAllocator {
    MT_CLASS(MtVirtualAllocator)

    // What precedes a block. The names are ours.
    struct Block {
        static Block* of(void* p) {
            return static_cast<Block*>(p) - 1;
        }

        char unk00[0x10];
        u32 mUnits; // of 16 bytes, with this header
        char unk14[0xc];
    };

    virtual ~MtVirtualAllocator();
    virtual void vf10(MtPropertyList* list);
    virtual void* memAlloc(u32 size, u32 align);
    virtual void* memAlloc(u32 size, u32 align, u32 id);
    // The original has zero in the slot of vf28: nothing is known of its body.
    virtual void* vf28(u32, u32, u32, u32);
    virtual void memFree(void* p);
    virtual u32 vf30(void* p);
    virtual void vf34(); // arguments not known

    char unk4c[0x24c];
    void* mpArea;
    char unk29c[0x10];
};

#endif
