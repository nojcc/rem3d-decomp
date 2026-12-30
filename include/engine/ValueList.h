#ifndef ENGINE_VALUE_LIST_H
#define ENGINE_VALUE_LIST_H

#include "engine/MtAllocator.h"

// What a list of values holds: the memory is that of the fifth allocator, and the list frees it itself. It has no
// virtual functions of its own; the lists that have them derive from it. The names are ours.
template <class T> struct ValueList {
    ValueList() {
        mNum = mCapacity = 0;
        mpArray = 0;
    }
    // Probably empties the list.
    void clear() {
        if (mpArray) {
            freeMemory(mpArray);
            mpArray = 0;
        }
        mNum = 0;
        mCapacity = 0;
    }

    u32 mNum;
    u32 mCapacity;
    T* mpArray;
};

#endif
