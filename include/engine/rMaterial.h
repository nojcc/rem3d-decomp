#ifndef ENGINE_R_MATERIAL_H
#define ENGINE_R_MATERIAL_H

#include "engine/cResource.h"

namespace nDraw {
class Resource;
}

// The materials of models. Only what is used is declared; the registered size is 0x68.
class rMaterial : public cResource {
    MT_CLASS(rMaterial)

    // Slot the vtable has; nothing is known of the function.
    virtual void vf40();
    virtual nDraw::Resource* vf44(u32 no); // one of them
    virtual u32 vf48();                    // how many there are

    u8 unk60[8];
};

#endif
