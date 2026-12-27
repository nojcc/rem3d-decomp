#ifndef ENGINE_UNK00678B94_H
#define ENGINE_UNK00678B94_H

#include "types.h"

// A received packet, read through two positions. The class that it is has not been found.
class Unk00678b94 {
  public:
    // The next bytes at each of the two positions, or null when fewer are left. Not inline.
    const void* FUN_00678b94(u32 size);
    const void* FUN_00678dbc(u32 size);
};

#endif
