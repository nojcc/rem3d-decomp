#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0010)

const MtDTI* aS0010::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0010::vf30() {
    return aMercenaries::vf30();
}

void aS0010::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 1;
}

void aS0010::vf38() {
    aMercenaries::vf38();
}

void aS0010::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0010::vf40() const {
    return DAT_008ab708[1];
}

const char* aS0010::vf4C() const {
    return DAT_008ab708[0];
}

s32 aS0010::vf50() const {
    return 1;
}

} // namespace mercs
