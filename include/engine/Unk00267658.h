#ifndef ENGINE_UNK00267658_H
#define ENGINE_UNK00267658_H

#include "types.h"

// Probably a critical section.
class Unk00267658 {
  public:
    Unk00267658();
    ~Unk00267658() {
        unk08 = -1;
    }
    void FUN_0080a9f0(); // probably enters it
    void FUN_0080aa64(); // probably leaves it

    s32 unk00;
    s32 unk04;
    s32 unk08;
};

#endif
