#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0020)

const MtDTI* aS0020::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0020::vf30() {
    return aMercenaries::vf30();
}

void aS0020::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 2;
}

void aS0020::vf38() {
    aMercenaries::vf38();
}

void aS0020::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0020::vf40() const {
    return DAT_008ab718[1];
}

const char* aS0020::vf4C() const {
    return DAT_008ab718[0];
}

s32 aS0020::vf50() const {
    return 2;
}

} // namespace mercs
