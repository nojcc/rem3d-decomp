#ifndef GAME_C_SWITCH_PARTS_H
#define GAME_C_SWITCH_PARTS_H

#include "game/rSwitchParts.h"
#include "engine/cScopedResource.h"

class uModel;

namespace mercs {

// 40 bytes. Turns the parts of a model on and off. The names of the members that no property gives, and of the
// functions, are ours.
class cSwitchParts : public MtObject {
    MT_CLASS(cSwitchParts)

    cSwitchParts();
    virtual ~cSwitchParts();
    virtual void vf10(MtPropertyList* list);

    void FUN_00501ef8(u32 crc);                        // sets the sequence set's crc
    bool FUN_00501f58(const char* setName, s32 index); // probably whether the set turns that part on
    void FUN_00501ffc();                               // not written; probably applies the sets to the model
    void FUN_0050212c();
    void FUN_00502144(uModel* model);                  // probably sets the model and finds its parts
    void FUN_00501a10(rSwitchParts* resource);         // probably sets the resource
    void FUN_00501ac8(const char* setName, s32 index); // probably turns that part on

    uModel* mpModel;
    s8 unk08;
    cScopedResource<rSwitchParts> mResource;
    u32 mPartsSetCrc[4];
    u32 mSequenceSetCrc;
};

} // namespace mercs

#endif
