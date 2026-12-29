#include "game/aMercenaries.h"

#include "game/aMerceArea.h"
#include "game/sGameEffect.h"

extern template class MtSingleton<mercs::sGameEffect>;

namespace mercs {

MT_NEW_INSTANCE(aS0040)

const MtDTI* aS0040::vf28() {
    return dtiOf<aMerceArea>();
}

bool aS0040::vf30() {
    return aMercenaries::vf30();
}

void aS0040::vf34() {
    aMercenaries::vf34();
    sGameEffect::getInstance()->unk108 = 4;
}

void aS0040::vf38() {
    aMercenaries::vf38();
}

void aS0040::vf3C() {
    aMercenaries::vf3C();
}

const char* aS0040::vf40() const {
    return DAT_008ab738[1];
}

const char* aS0040::vf4C() const {
    return DAT_008ab738[0];
}

s32 aS0040::vf50() const {
    return 4;
}

} // namespace mercs
