#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap008)

const MtDTI* aCap008::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap008::vf30() {
    return aCapcom::vf30();
}

void aCap008::vf34() {
    aCapcom::vf34();
}

void aCap008::vf38() {
    aCapcom::vf38();
}

void aCap008::vf3C() {
    aCapcom::vf3C();
}

const char* aCap008::vf40() const {
    return DAT_008ab648;
}

} // namespace mercs
