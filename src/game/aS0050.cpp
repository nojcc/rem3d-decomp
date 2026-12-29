#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0050)

const MtDTI* aS0050::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0050::vf30() {
    return aMercenaries::vf30();
}

void aS0050::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 5;
}

void aS0050::vf38() {
    aMercenaries::vf38();
}

void aS0050::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0050::vf40() const {
    return DAT_008ab748[1];
}

const char* aS0050::vf4C() const {
    return DAT_008ab748[0];
}

s32 aS0050::vf50() const {
    return 5;
}

} // namespace mercs
