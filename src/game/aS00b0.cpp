#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS00b0)

const MtDTI* aS00b0::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS00b0::vf30() {
    return aMercenaries::vf30();
}

void aS00b0::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 11;
}

void aS00b0::vf38() {
    aMercenaries::vf38();
}

void aS00b0::vf3C() {
    aMercenaries::vf3C();
}

const char* aS00b0::vf40() const {
    return DAT_008ab7a8[1];
}

const char* aS00b0::vf4C() const {
    return DAT_008ab7a8[0];
}

s32 aS00b0::vf50() const {
    return 11;
}

} // namespace mercs
