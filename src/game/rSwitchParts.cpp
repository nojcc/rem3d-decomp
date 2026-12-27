#include "game/rSwitchParts.h"
#include "game/cSwitchParam.h"
#include "engine/MtDTI.h"
#include "engine/MtPropertyList.h"

namespace mercs {

#ifdef NON_MATCHING
// The inlined constructor stores the list's members through a register of their own.
MT_NEW_INSTANCE(rSwitchParts)
#endif

rSwitchParts::~rSwitchParts() {
}

void rSwitchParts::vf10(MtPropertyList* list) {
    cResource::vf10(list);
}

#ifdef NON_MATCHING
// The original has a call here that the linker removed, probably to an empty function of the base; cResource::vf18
// has no address to name.
void rSwitchParts::vf3C() {
    cResource::vf18();
    mSetList.deleteAll();
}
#endif

u32* rSwitchParts::FUN_006fdae8(u32 crc) const {
    for (u32 i = 0; i < mSetList.mLength; i++) {
        cSwitchParam* param = static_cast<cSwitchParam*>(mSetList.mpArray[i]);
        if (FUN_00478bfc(param->mSet.mName.c_str(), 0xffffffff) == crc) {
            return param->mSet.mBits;
        }
    }
    return 0;
}

} // namespace mercs
