#include "game/uGUI_StaffRoll.h"

#include "engine/cPrim.h"
#include "engine/sLtPrimitive.h"

namespace mercs {

#ifdef NON_MATCHING
// 004beedc. Differs in two calls: the original has cPrimBuffer::FUN_001ca3a0 in place, and it asks for the depth and
// checks its sign. Registers and stack slots differ with them.
void uGUI_StaffRoll::vf2C(cDraw* context) {
    uBioGUI::vf2C(context);
    cPrim* prim = sLtPrimitive::getInstance()->FUN_001f7714(context, 2, 0);
    prim->fillRect(0.0f, 0.0f, 0.0f, DAT_009b6494, 400, 240, DAT_008be760);
}
#endif

} // namespace mercs
