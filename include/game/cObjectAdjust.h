#ifndef GAME_C_OBJECT_ADJUST_H
#define GAME_C_OBJECT_ADJUST_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"

namespace mercs {

class rCollisionAdjust;
class uCharaBase;

// What a cObjectAdjust keeps one of for each of its shapes. Only the member used is declared; the name is ours.
struct Unk005e9260 {
    char unk00[0x8c];
    u8 unk8C; // probably the kind of the shape
    char unk8D[0xb];
    MtVector3 unk98[2]; // probably its two ends
    char unkB8[8];
    f32 unkC0; // probably its radius
    char unkC4[0x26];
    u8 unkEA;

    // The names are ours.
    MtVector3 getEnd(u32 no) const {
        return unk98[no];
    }
    f32 getRadius() const {
        return unkC0;
    }
    void setEnd(u32 no, const MtVector3& v) {
        unk98[no] = v;
    }
    void setRadius(f32 v) {
        unkC0 = v;
    }
};

// A part of a character. Only the members used are declared.
class cObjectAdjust : public MtObject {
    MT_CLASS(cObjectAdjust)

    virtual void vf18();
    void FUN_005e8eac(u32 arg1, s32 arg2);
    void FUN_005e83f8(MtVector3* pos); // probably moves the position out of objects
    void FUN_005e8fac();
    bool FUN_005e80d0(rCollisionAdjust* resource, uCharaBase* owner); // probably sets up from it
    MtVector3 getUnk48() const {                                      // the name is ours
        return unk48;
    }
    void FUN_005e9270(bool flag, f32 value);
    Unk005e9260* FUN_005e9260(s32 no);

    char unk04[0x38];
    s32 unk3C; // probably how many there are
    char unk40[8];
    MtVector3 unk48; // added to the position's move
    u8 unk58;        // the flag FUN_005e9270 was last given
    char unk59[0x237];
};

} // namespace mercs

#endif
