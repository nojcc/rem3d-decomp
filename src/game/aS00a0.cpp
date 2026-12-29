#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS00a0)

const MtDTI* aS00a0::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS00a0::vf30() {
    return aMercenaries::vf30();
}

void aS00a0::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 10;
}

void aS00a0::vf38() {
    aMercenaries::vf38();
}

void aS00a0::vf3C() {
    aMercenaries::vf3C();
}

const char* aS00a0::vf40() const {
    return DAT_008ab798[1];
}

const char* aS00a0::vf4C() const {
    return DAT_008ab798[0];
}

s32 aS00a0::vf50() const {
    return 10;
}

} // namespace mercs
