#ifndef ENGINE_MT_STL_ALLOCATOR_H
#define ENGINE_MT_STL_ALLOCATOR_H

#include <memory>

#include "engine/MtAllocator.h"

// The allocator of the standard library's containers: theirs, with the memory taken from the fourth of DAT_008ee120.
// The name is ours.
template <class T> class MtStlAllocator : public std::allocator<T> {
  public:
    template <class U> struct rebind {
        typedef MtStlAllocator<U> other;
    };

    MtStlAllocator() {
    }
    template <class U> MtStlAllocator(const MtStlAllocator<U>&) {
    }

    T* allocate(size_t num, typename std::allocator<void>::const_pointer = 0) {
        return static_cast<T*>(DAT_008ee120[3]->memAlloc(num * sizeof(T), 16));
    }
    void deallocate(T* p, size_t) {
        DAT_008ee120[3]->memFree(p);
    }
};

#endif
