#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0060)

const MtDTI* aS0060::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0060::vf30() {
    return aMercenaries::vf30();
}

void aS0060::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 6;
}

void aS0060::vf38() {
    aMercenaries::vf38();
}

void aS0060::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0060::vf40() const {
    return DAT_008ab758[1];
}

const char* aS0060::vf4C() const {
    return DAT_008ab758[0];
}

s32 aS0060::vf50() const {
    return 6;
}

} // namespace mercs
