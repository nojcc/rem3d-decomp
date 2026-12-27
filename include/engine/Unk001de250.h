#ifndef ENGINE_UNK_001DE250_H
#define ENGINE_UNK_001DE250_H

#include "types.h"

class MtStream;

// Probably a buffered reader of a stream.
class Unk001de250 {
  public:
    Unk001de250(MtStream* stream, u32 size);
    virtual ~Unk001de250();
    virtual void vf08();
    virtual u32 vf0C(); // the next four bytes

    void FUN_001dd668(char* str, u32 size); // the next string
    u32 FUN_001de0f8();                     // the next value, of fewer than four bytes

    MtStream* mpStream;
    char unk08[0x10];
};

#endif
