#ifndef ENGINE_MT_CTR_HEAP_ALLOCATOR_H
#define ENGINE_MT_CTR_HEAP_ALLOCATOR_H

#include "engine/MtCtrAllocator.h"

class MtCtrHeapAllocator : public MtCtrAllocator {
    MT_CLASS(MtCtrHeapAllocator)

    virtual ~MtCtrHeapAllocator();
};

#endif
