#include "game/uSubBG_Union.h"

#include "engine/cPrim.h"
#include "engine/sLtPrimitive.h"

namespace mercs {

#ifdef NON_MATCHING
// 004bbbc0. Differs: the original has cPrimBuffer::FUN_001ca3a0 in place, and it asks for the depth and checks its
// sign: the linker put the callee's "mov r0, #0" in place of the call, so which function it is cannot be told.
// Registers and stack slots differ with them.
void uSubBG_Union::vf2C(cDraw* context) {
    rTexture* texture = mpTexture;
    if (!texture) {
        return;
    }
    cPrim* prim = sLtPrimitive::getInstance()->FUN_001f7714(context, 2, 0);
    prim->setTexture(texture);
    prim->drawRect(0.0f, 0.0f, 0.0f, MtVector2(320.0f, 240.0f), nPrim::TexRect(41, 1, 320, 240),
                   MtColor(128, 128, 128, 255), DAT_008be768, 0);
}
#endif

} // namespace mercs
