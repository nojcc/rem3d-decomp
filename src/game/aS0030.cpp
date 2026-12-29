#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0030)

const MtDTI* aS0030::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0030::vf30() {
    return aMercenaries::vf30();
}

void aS0030::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 3;
}

void aS0030::vf38() {
    aMercenaries::vf38();
}

void aS0030::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0030::vf40() const {
    return DAT_008ab728[1];
}

const char* aS0030::vf4C() const {
    return DAT_008ab728[0];
}

s32 aS0030::vf50() const {
    return 3;
}

} // namespace mercs
