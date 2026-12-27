#ifndef ENGINE_UNK_001DDD30_H
#define ENGINE_UNK_001DDD30_H

#include "types.h"

// Probably a buffered reader over a stream: resources load their values through it. The name is after its first
// function.
class Unk001ddd30 {
  public:
    virtual ~Unk001ddd30();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual f32 vf20(); // reads a float

    // Reads size bytes to dst and returns how many it read.
    u32 FUN_001ddd30(void* dst, u32 size);
};

#endif
