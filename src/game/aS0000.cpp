#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0000)

const MtDTI* aS0000::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0000::vf30() {
    return aMercenaries::vf30();
}

#ifdef NON_MATCHING
// The original sets r1 to 0 before it loads the instance (0x4e47d0); the compiler here loads the instance first.
void aS0000::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 0;
}
#endif

void aS0000::vf38() {
    aMercenaries::vf38();
}

void aS0000::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0000::vf40() const {
    return DAT_008ab6f8[1];
}

const char* aS0000::vf4C() const {
    return DAT_008ab6f8[0];
}

s32 aS0000::vf50() const {
    return 0;
}

} // namespace mercs
