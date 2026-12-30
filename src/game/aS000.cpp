#include "game/aS000.h"

#include "game/Unk004e9718.h"
#include "game/sItem.h"

extern template class MtSingleton<mercs::Unk004e9718>;

namespace mercs {

extern template class Unk00899720<sItem>;

MT_NEW_INSTANCE(aS000)

aS000::~aS000() {
}

#ifdef NON_MATCHING
// The original puts the 1 it returns in r4 before the call; the compiler here sets r0 after it.
bool aS000::vf30() {
    sItem::getInstance()->FUN_0055cfe4();
    return true;
}
#endif

#ifdef NON_MATCHING
// The original sets r1 to 2 before it loads the 0.0f; the compiler here loads the 0.0f first.
void aS000::vf34() {
    Unk004e9718::getInstance()->FUN_004e9718(2, 0.0f);
}
#endif

void aS000::vf38() {
}

void aS000::vf3C() {
}

const char* aS000::vf40() const {
    return DAT_008ab860;
}

} // namespace mercs
