#ifndef ENGINE_XOR_SHIFT128_H
#define ENGINE_XOR_SHIFT128_H

#include "types.h"

// The state of a generator of random numbers that starts from the usual four seeds. The names are ours.
struct XorShift128 {
    XorShift128() : x(123456789), y(362436069), z(521288629), w(88675123) {
    }

    u32 x, y, z, w;
};

#endif
