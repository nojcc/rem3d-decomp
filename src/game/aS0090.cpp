#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0090)

const MtDTI* aS0090::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0090::vf30() {
    return aMercenaries::vf30();
}

void aS0090::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 9;
}

void aS0090::vf38() {
    aMercenaries::vf38();
}

void aS0090::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0090::vf40() const {
    return DAT_008ab788[1];
}

const char* aS0090::vf4C() const {
    return DAT_008ab788[0];
}

s32 aS0090::vf50() const {
    return 9;
}

} // namespace mercs
