#ifndef GAME_R_SWITCH_PARTS_H
#define GAME_R_SWITCH_PARTS_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

namespace mercs {

// 120 bytes. The sets of parts that a cSwitchParts turns on and off. The names of the members are ours.
class rSwitchParts : public cResource {
    MT_CLASS(rSwitchParts)

    rSwitchParts() {
        mAttr = 0x12;
        FUN_005023d8();
    }
    virtual ~rSwitchParts();
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const {
        return "swp";
    }
    virtual bool vf2C(MtStream& stream); // loads the sets
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C(); // empties the list

    void FUN_005023d8(); // empties the list and adds the two sets every file has
    // Probably the bit set of the parts that the set with this crc turns on. The name is ours.
    u32* FUN_006fdae8(u32 crc) const;

    MtArray mSetList; // of cSwitchParam
    char unk74[4];
};

} // namespace mercs

#endif
