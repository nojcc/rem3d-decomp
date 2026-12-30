#ifndef ENGINE_UNK_0066DE50_H
#define ENGINE_UNK_0066DE50_H

#include "types.h"

// Probably a random number generator.
class Unk0066de50 {
  public:
    Unk0066de50();
    explicit Unk0066de50(u32 seed);
    void FUN_0066dcc0(u32 seed); // probably restarts the numbers from a seed
    u32 FUN_0066dd6c();          // probably the next number

    u32 unk0[4];
};

extern Unk0066de50 DAT_0090dc70;

#endif
