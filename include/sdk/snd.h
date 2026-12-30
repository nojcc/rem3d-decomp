#ifndef SDK_SND_H
#define SDK_SND_H

#include "types.h"

// One voice of the sound library. The name of the type and those of its members are ours.
struct SndVoice {
    void FUN_003a3014(f32 pitch); // probably sets its pitch
    void FUN_003a5e74(u32 state); // probably sets whether it plays
    void FUN_003a56ac(u32 type);  // probably sets which of its filters it uses
    // Probably set the coefficients of those filters, in the library's fixed point.
    void FUN_003a5d9c(const s16* coefficients);
    void FUN_003a5ddc(const s16* coefficients);
};

// Probably frees a voice of the sound library. It hands the voice to the object whose pointer is at 0x91bd2c, so it is
// taken to be a static member of that object's class: the link order does not allow a free function here.
class Unk0091bd2c {
  public:
    static void FUN_003a502c(SndVoice* voice);
};

#endif
