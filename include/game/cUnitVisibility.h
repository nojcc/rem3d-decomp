#ifndef GAME_C_UNIT_VISIBILITY_H
#define GAME_C_UNIT_VISIBILITY_H

#include "engine/MtBitArray.h"
#include "engine/MtObject.h"
#include "engine/MtString.h"
#include "engine/Unk001de250.h"
#include "engine/Unk005e4824.h"

namespace mercs {

// Probably which directions a unit is seen from: a name, and a flag for each of eight directions.
class cUnitVisibility : public MtObject {
    MT_CLASS(cUnitVisibility)

    cUnitVisibility() {
        for (u32 i = 0; i < 8; i++) {
            FUN_005ca110(i, true);
        }
    }
    virtual ~cUnitVisibility();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // empties the name and clears the flags

    // Reads one entry of a file. These two have no address: the names are ours.
    bool load(Unk001de250& in) {
        vf18();
        u32 magic = in.vf0C();
        Unk005e4824 version(in.vf0C());
        Unk005e4824 current(0, 2);
        if (magic != 0x54494e55 /* "UNIT" */ || version != current) {
            return false;
        }
        char name[0x100];
        in.FUN_001dd668(name, sizeof(name));
        mName = name;
        mVisible.setWord(0, in.vf0C());
        return true;
    }
    bool isVisible(u32 i) const {
        return mVisible.test(i);
    }
    void FUN_005ca110(u32 i, bool visible); // sets one flag

    // The accessors of the flags, each with the label of its property.
    bool FUN_00713370() const; // +Z
    bool FUN_00713380() const; // +Z+X
    bool FUN_00713390() const; // +X
    bool FUN_007133a0() const; // -Z+X
    bool FUN_007133b0() const; // -Z
    bool FUN_007133c0() const; // -Z-X
    bool FUN_007133d0() const; // -X
    bool FUN_007133e0() const; // +Z-X

    void FUN_005ca104(bool visible);
    void FUN_005ca140(bool visible);
    void FUN_005ca14c(bool visible);
    void FUN_005ca158(bool visible);
    void FUN_005ca164(bool visible);
    void FUN_005ca170(bool visible);
    void FUN_005ca17c(bool visible);
    void FUN_005ca188(bool visible);

    MtString mName;
    MtBitArray<64> mVisible;
};

} // namespace mercs

#endif
