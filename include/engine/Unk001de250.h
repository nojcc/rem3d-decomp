#ifndef ENGINE_UNK_001DE250_H
#define ENGINE_UNK_001DE250_H

#include "types.h"

class MtStream;

// Probably a buffered reader of a stream: resources load their values through it.
class Unk001de250 {
  public:
    Unk001de250(MtStream* stream, u32 size);
    virtual ~Unk001de250();
    virtual void vf08();
    virtual u32 vf0C(); // the next four bytes
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual f32 vf20(); // reads a float

    // Reads size bytes to dst and returns how many it read.
    u32 FUN_001ddd30(void* dst, u32 size);
    void FUN_001dd668(char* str, u32 size); // the next string
    u32 FUN_001de0f8();                     // the next value, of fewer than four bytes
    f32 FUN_001ddff0();                     // the next number

    MtStream* mpStream;
    char unk08[0x10];
};

#endif
