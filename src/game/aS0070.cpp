#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0070)

const MtDTI* aS0070::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0070::vf30() {
    return aMercenaries::vf30();
}

void aS0070::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 7;
}

void aS0070::vf38() {
    aMercenaries::vf38();
}

void aS0070::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0070::vf40() const {
    return DAT_008ab768[1];
}

const char* aS0070::vf4C() const {
    return DAT_008ab768[0];
}

s32 aS0070::vf50() const {
    return 7;
}

} // namespace mercs
