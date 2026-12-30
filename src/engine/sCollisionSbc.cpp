// The registered meshes and their array. One static initialiser registers these classes; it is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::cSbcArrayBP::cDBVTMaster)
MT_NEW_INSTANCE(sCollision::cSbcArrayBP)
MT_NEW_INSTANCE(sCollision::Sbc::Parts)
MT_NEW_INSTANCE(sCollision::Sbc)

sCollision::cSbcArrayBP::cDBVTMaster::~cDBVTMaster() {
}

sCollision::cSbcArrayBP::~cSbcArrayBP() {
}

sCollision::Sbc::Parts::~Parts() {
}

void sCollision::cSbcArrayBP::FUN_0014de94() {
    for (u32 i = 0; i < 32; i++) {
        mDBVTStopSbc[i].FUN_00301e90();
        mDBVTStopSbcParts[i].FUN_00301e90();
        mDBVTMoveSbcParts[i].FUN_00301e90();
    }
}

// Puts element, which is a mesh, at index of the list, if there is room there, and has it remember that index.
void sCollision::cSbcArrayBP::vf18(MtObject* element, u32 index) {
    static_cast<Sbc*>(element)->unk08 = index;
    MtObject** array = mpArray;
    u32 room = unk08;
    if (index < room) {
        array[index] = element;
    }
}
