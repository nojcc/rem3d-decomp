#ifndef DEMO_C_UNIT_VISIBILITY_H
#define DEMO_C_UNIT_VISIBILITY_H

#include "engine/MtBitArray.h"
#include "engine/MtObject.h"
#include "engine/MtString.h"
#include "engine/Unk001de250.h"
#include "engine/Unk005e4824.h"

namespace app {

// Probably which directions a unit is seen from: a name, and a flag for each of eight directions.
class cUnitVisibility : public MtObject {
    MT_CLASS(cUnitVisibility)

    cUnitVisibility() {
        for (u32 i = 0; i < 8; i++) {
            FUN_00448a34(i, true);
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
    void FUN_00448a34(u32 i, bool visible); // sets one flag

    // The accessors of the flags, each with the label of its property.
    bool FUN_006ed4e4() const; // +Z
    bool FUN_006ed4f4() const; // +Z+X
    bool FUN_006ed504() const; // +X
    bool FUN_006ed514() const; // -Z+X
    bool FUN_006ed524() const; // -Z
    bool FUN_006ed534() const; // -Z-X
    bool FUN_006ed544() const; // -X
    bool FUN_006ed554() const; // +Z-X

    void FUN_00448a28(bool visible);
    void FUN_00448a64(bool visible);
    void FUN_00448a70(bool visible);
    void FUN_00448a7c(bool visible);
    void FUN_00448a88(bool visible);
    void FUN_00448a94(bool visible);
    void FUN_00448aa0(bool visible);
    void FUN_00448aac(bool visible);

    MtString mName;
    MtBitArray<64> mVisible;
};

} // namespace app

#endif
