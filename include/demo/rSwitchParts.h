#ifndef DEMO_R_SWITCH_PARTS_H
#define DEMO_R_SWITCH_PARTS_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

namespace app {

// 120 bytes. The sets of parts that a cSwitchParts turns on and off. The names of the members are ours.
class rSwitchParts : public cResource {
    MT_CLASS(rSwitchParts)

    rSwitchParts() {
        mAttr = 0x12;
        FUN_003f0590();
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

    void FUN_003f0590(); // empties the list and adds the two sets every file has

    MtArray mSetList; // of cSwitchParam
    char unk74[4];
};

} // namespace app

#endif
