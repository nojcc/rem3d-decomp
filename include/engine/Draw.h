#ifndef ENGINE_DRAW_H
#define ENGINE_DRAW_H

#include "engine/MtMatrix.h"
#include "engine/MtObject.h"
#include "engine/MtVector.h"

class cDraw;

// Indexed by the depth state and unk08_16.
extern const u32 DAT_008bfddc[][5];

// What a GUI and the filters of its letters draw with; lives on the stack while the GUI is drawn. Only what is used
// is declared; the names of the members are ours.
class Draw : public MtObject {
    MT_CLASS(Draw)

    void FUN_0046aac0();
    void FUN_0046acc4();
    void FUN_0046b3d0();
    void FUN_0046b5e8(const MtVector4& scale, const MtVector4& color);

    cDraw* mpDraw;
    u32 unk08_0 : 8; // the number of scales and colours in use
    u32 mDrawPass : 4;
    u32 mDepthState : 4;
    u32 unk08_16 : 4;
    u32 unk08_20 : 4; // probably 1 while something is pending in mpDraw
    u32 unk08_24 : 4;
    u32 unk08_28 : 4;
    u32 unk0C_0 : 1; // probably set when the y axis points the other way
    u32 unk0C_1 : 31;
    u32 unk10;
    u32 unk14;
    u32 unk18_0 : 2;
    u32 unk18_2 : 8;
    u32 unk18_10 : 8;
    u32 unk18_18 : 8;
    u32 unk18_26 : 6;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    const MtMatrix* unk28;
    u8 unk2C; // the blend state that is set
    f32 unk30;
    u32 unk34;
    MtMatrix unk38;       // probably the matrix of the instance that is drawn
    MtVector4 unk78[32];  // probably the colour scales, one for each instance drawn inside another
    MtVector4 unk278[32]; // probably the colours that go with them
    MtMatrix unk478;      // probably the view matrix without its last row
};

#endif
