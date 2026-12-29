#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap009)

const MtDTI* aCap009::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap009::vf30() {
    return aCapcom::vf30();
}

void aCap009::vf34() {
    aCapcom::vf34();
}

void aCap009::vf38() {
    aCapcom::vf38();
}

void aCap009::vf3C() {
    aCapcom::vf3C();
}

const char* aCap009::vf40() const {
    return DAT_008ab658;
}

} // namespace mercs
