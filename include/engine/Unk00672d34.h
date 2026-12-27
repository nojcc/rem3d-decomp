#ifndef ENGINE_UNK00672D34_H
#define ENGINE_UNK00672D34_H

#include "types.h"

// What a protocol writes its packets into. Only two of its virtual functions are used, and the class that it is has
// not been found.
class Unk00672d34 {
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual u32 vf1C(); // the room in it
    virtual void vf20();
    virtual void vf24();
    virtual void vf28(const void* data, u32 size, bool flag); // writes into it
};

#endif
