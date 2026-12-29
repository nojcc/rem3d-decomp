#ifndef ENGINE_UNK_0046B3D0_H
#define ENGINE_UNK_0046B3D0_H

#include "engine/MtVector.h"

class cDraw;

// Indexed by the depth state and unk08_16.
extern const u32 DAT_008bfddc[][5];

// Probably what a GUI instance draws with. Only what is used is declared.
class Unk0046b3d0 {
  public:
    void FUN_0046aac0();
    void FUN_0046acc4();
    void FUN_0046b3d0();
    void FUN_0046b5e8(const MtVector4& scale, const MtVector4& color);

    u32 unk00;
    cDraw* unk04;
    u32 unk08_0 : 8;
    u32 mDrawPass : 4;
    u32 mDepthState : 4;
    u32 unk08_16 : 4;
    u32 unk08_20 : 12;
    char unk0C[0xc];
    u32 unk18_0 : 2;
    u32 unk18_2 : 8;
    u32 unk18_10 : 8;
    u32 unk18_18 : 8;
    u32 unk18_26 : 6;
    char unk1C[0x10];
    u8 unk2C;
};

#endif
