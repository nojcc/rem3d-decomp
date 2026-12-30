// MtObject's inline operators need MtAllocator, which derives from MtObject: MtObject.h includes this file after
// the class, so it comes first here.
#include "engine/MtObject.h"

#ifndef ENGINE_MT_ALLOCATOR_H
#define ENGINE_MT_ALLOCATOR_H

#include "engine/Unk00267658.h"

extern u8 DAT_008b6444; // probably whether there is more than one thread yet

// A source of memory. vf10 names mName, mType, mAttr, mTotalSize, mUsedSize and mMaxUsedSize; the other names are ours.
// By the link order the function that frees comes after the registration class and before the two that allocate; ours
// fit that.
class MtAllocator : public MtObject {
    MT_CLASS(MtAllocator)

    virtual ~MtAllocator();
    virtual void vf10(MtPropertyList* list);
    // Probably set the allocator up: vf18 also puts it in the list of them.
    virtual void vf18(const char* name, u16 type, u32 unk, u16 attr);
    virtual void vf1C(const char* name, u16 type, u32 unk, u16 attr);
    virtual void* memAlloc(u32 size, u32 align) = 0;
    virtual void* memAlloc(u32 size, u32 align, u32 id) = 0; // id: the class's, from its registration
    virtual void* vf28(u32 size, u32 align, u32 id, u32 flags) = 0;
    virtual void memFree(void* p) = 0; // the name is ours, made after memAlloc
    virtual u32 vf30(void* p) = 0;     // the size of a block

    // Enter and leave the critical section, if mAttr asks for it.
    void FUN_0018d13c();
    // Probably a weak symbol: five functions end with a call to it and nothing branches to it.
    __attribute__((weak)) void FUN_0018d1dc();
    // Whether those two use the critical section. The name is ours.
    bool usesLock() {
        return (mAttr & 2) || ((mAttr & 4) && DAT_008b6444);
    }
    u32 FUN_0018cd68(); // the size in use
    u32 FUN_0018cd70(); // the size left
    u32 FUN_0018cd80(); // the whole size
    // What vf10 sets the computed sizes with: nothing.
    void FUN_0018d1d8(u32 value);
    // vf10's sizes.
    void FUN_0018cf34(MtPropertyList* list);
    void FUN_0080c8d0(); // puts the allocator in the list of them
    void FUN_0066d354(); // takes the allocator out of the list of them
    // Gives back the memory an allocator of this type works in.
    static void FUN_0066d3b4(u32 type, void* p);

    u32 mUsedSize;
    u32 mMaxUsedSize;
    u32 mTotalSize;
    char mNameBuffer[0x20];
    const char* mName;
    u16 mType;
    u16 mAttr;
    u32 mThreadId; // of the thread that set it up, probably
    Unk00267658 mCriticalSection;
    u32 unk48;
};

// The allocators by the index a registration holds.
extern MtAllocator* DAT_008ee120[];

// Frees memory of the fifth of them; the name is ours.
template <class T> inline void freeMemory(T* p) {
    DAT_008ee120[4]->memFree(p);
}

// Memory for num elements from the allocator the registration names; the name is ours.
template <class T> inline T* allocArray(const MtDTI& dti, u32 num) {
    u32 size = num * sizeof(T);
    return static_cast<T*>(dti.FUN_008048e0()->memAlloc(size, 16));
}

#endif
