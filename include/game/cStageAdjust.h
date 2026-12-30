#ifndef GAME_C_STAGE_ADJUST_H
#define GAME_C_STAGE_ADJUST_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"

namespace mercs {

class uCharaBase;

// Probably what the last check against the stage found. The name is ours.
struct Unk005e6e2c {
    MtVector3 unk00;
    MtVector3 unk10;
    MtVector3 unk20;
    u32 unk30[4]; // flags in the first
    u32 unk40;
    u32 unk44;
};

// A part of a character. Only the members used are declared; the names of the members and setters are ours.
class cStageAdjust : public MtObject {
    MT_CLASS(cStageAdjust)

    void unkEmpty(); // empty; out of line, so that calling it leaves the image's nop; the name is ours
    void FUN_005e6e2c();
    void FUN_005e7a00(u32 id); // probably makes its remote procedure
    // Probably sets it up: its size, where, for whom, which shape and the gravity.
    void FUN_005e7ae4(f32 arg1, f32 arg2, const MtVector3& pos, uCharaBase* owner, u32 arg5, u32 arg6, u32 arg7,
                      f32 gravity);
    void FUN_005e6eb8(MtVector3* pos); // probably moves the position out of the stage
    MtVector3 getUnk30() const {       // the name is ours
        return unk30;
    }
    void setUnk04(bool value);
    void setUnk71(bool value);
    void setUnk130(bool value);
    u32 isUnk88() const { // the 0x40 of the first flags; the name is ours
        Unk005e6e2c found = unk88;
        return found.unk30[0] & 0x40;
    }
    void putUnk130(bool value) { // the name is ours
        unk130 = value;
    }
    void putUnk70(bool value) { // the name is ours
        unk70 = value;
    }
    void putUnk71(bool value) { // the name is ours
        unk71 = value;
    }

    bool unk04;
    u8 unk05;
    u8 unk06;
    u8 unk07;
    char unk08[0x28];
    MtVector3 unk30; // added to the position's move
    u8 unk40;
    char unk41[3];
    u32 unk44;
    char unk48[4];
    f32 unk4C;
    f32 unk50;
    char unk54[0x18];
    f32 unk6C;
    bool unk70;
    u8 unk71;
    char unk72[2];
    u32 unk74; // bit 0: probably whether it is on the ground
    char unk78[0x10];
    Unk005e6e2c unk88;
    char unkD0[0x60];
    bool unk130;
    char unk131[7];
    void (uCharaBase::*unk138)(); // probably called when the stage adjusts the character
    char unk140[8];
};

} // namespace mercs

#endif
