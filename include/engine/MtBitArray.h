#ifndef ENGINE_MT_BIT_ARRAY_H
#define ENGINE_MT_BIT_ARRAY_H

#include "types.h"
#include <string.h>

// A fixed number of flags, packed in words. These functions have no address: the names of the class and of
// the functions are ours.
template <u32 N> class MtBitArray {
  public:
    MtBitArray() {
        clear();
    }
    void clear() {
        memset(mWords, 0, sizeof(mWords));
    }
    bool test(u32 i) const {
        return (mWords[i >> 5] & (1 << (i & 31))) != 0;
    }
    u32 getWord(u32 n) const {
        const u32* words = mWords;
        return words[n];
    }
    void setWord(u32 n, u32 word) {
        mWords[n] = word;
    }
    void set(u32 i) {
        u32 n = i >> 5;
        u32 mask = 1 << (i & 31);
        setWord(n, getWord(n) | mask);
    }

    void reset(u32 i) {
        u32 n = i >> 5;
        u32 mask = 1 << (i & 31);
        setWord(n, getWord(n) & ~mask);
    }

    u32 mWords[(N + 31) / 32];
};

#endif
