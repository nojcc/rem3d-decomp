#ifndef ENGINE_MT_NEW_H
#define ENGINE_MT_NEW_H

#include "types.h"

// The global array new takes a second argument of four bytes by value and ignores it: it returns null rather than
// throwing. The function leaves it unread and its callers leave it unset. The names are ours.
struct Unk00722300 {
    u32 unk0;

    Unk00722300() {
    }
};

void* operator new[](size_t size, Unk00722300 unused) throw();
// The same for one object.
void* operator new(size_t size, Unk00722300 unused) throw();

#endif
