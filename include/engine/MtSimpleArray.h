#ifndef ENGINE_MT_SIMPLE_ARRAY_H
#define ENGINE_MT_SIMPLE_ARRAY_H

#include "types.h"

// A pointer to an array the holder owns, and its length. The names are ours.
template <class T> struct MtSimpleArray {
    T* mpData;
    s32 mNum;

    MtSimpleArray() : mpData(0), mNum(0) {
    }
    ~MtSimpleArray() {
        delete[] mpData;
    }
    T& operator[](s32 no) {
        return mpData[no];
    }
    void swap(MtSimpleArray& other) {
        T* data = mpData;
        mpData = other.mpData;
        other.mpData = data;
        s32 num = mNum;
        mNum = other.mNum;
        other.mNum = num;
    }
    // Frees the array.
    void clear() {
        MtSimpleArray().swap(*this);
    }
};

#endif
