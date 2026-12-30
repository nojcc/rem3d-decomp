#ifndef GAME_C_OBJECT_ADJUST_H
#define GAME_C_OBJECT_ADJUST_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"

namespace mercs {

class rCollisionAdjust;
class uCharaBase;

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

    char unk04[0x44];
    MtVector3 unk48; // added to the position's move
    u8 unk58;        // the flag FUN_005e9270 was last given
    char unk59[0x237];
};

} // namespace mercs

#endif
