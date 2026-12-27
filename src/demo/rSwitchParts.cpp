#include "demo/rSwitchParts.h"
#include "engine/MtPropertyList.h"

namespace app {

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

} // namespace app
