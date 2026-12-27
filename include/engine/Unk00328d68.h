#ifndef ENGINE_UNK00328D68_H
#define ENGINE_UNK00328D68_H

#include "types.h"

// Where it lies, FUN_003274b0 cannot be a free function.
class Unk00915150 {
  public:
    static Unk00915150* FUN_003274b0();
};

// What FUN_00328d68 reads. The names are ours.
struct Unk00328d68Status {
    u16 x;
    u16 y;
    u8 touch;
    u8 unk05[3];
};

// Probably reads the touch screen.
class Unk00328d68 {
  public:
    Unk00328d68() : unk00(Unk00915150::FUN_003274b0()), unk04(-1), unk08(-1), unk0C(-1) {
    }
    bool FUN_00328d68(Unk00328d68Status* status);

    Unk00915150* unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
};

#endif
