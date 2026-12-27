// MtObject's inline operators need MtAllocator, which derives from MtObject: MtObject.h includes this file after
// the class, so it comes first here.
#include "engine/MtObject.h"

#ifndef ENGINE_MT_ALLOCATOR_H
#define ENGINE_MT_ALLOCATOR_H

class MtAllocator : public MtObject {
    MT_CLASS(MtAllocator)

    virtual void vf18();
    virtual void vf1C();
    virtual void* alloc(u32 size, u32 align);
    virtual void* alloc(u32 size, u32 align, u32 id); // id: the class's, from its registration
    virtual void vf28();
    virtual void free(void* p);

    char unk04[0x48];
};

// The allocators by the index a registration holds.
extern MtAllocator* DAT_008ee120[];

#endif
