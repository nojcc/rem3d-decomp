#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0080)

const MtDTI* aS0080::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0080::vf30() {
    return aMercenaries::vf30();
}

void aS0080::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 8;
}

void aS0080::vf38() {
    aMercenaries::vf38();
}

void aS0080::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0080::vf40() const {
    return DAT_008ab778[1];
}

const char* aS0080::vf4C() const {
    return DAT_008ab778[0];
}

s32 aS0080::vf50() const {
    return 8;
}

} // namespace mercs
