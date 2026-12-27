#ifndef DEMO_C_SWITCH_PARTS_H
#define DEMO_C_SWITCH_PARTS_H

#include "demo/rSwitchParts.h"
#include "engine/cScopedResource.h"

class uModel;

namespace app {

// 40 bytes. Turns the parts of a model on and off. The names of the members that no property gives, and of the
// functions, are ours.
class cSwitchParts : public MtObject {
    MT_CLASS(cSwitchParts)

    cSwitchParts();
    virtual ~cSwitchParts();
    virtual void vf10(MtPropertyList* list);

    void FUN_003f0154(u32 crc); // sets the sequence set's crc
    void FUN_003f01b4();        // not written; probably applies the sets to the model

    uModel* mpModel;
    s8 unk08;
    cScopedResource<rSwitchParts> mResource;
    u32 mPartsSelectCrc[4];
    u32 mSequenceSetCrc;
};

} // namespace app

#endif
