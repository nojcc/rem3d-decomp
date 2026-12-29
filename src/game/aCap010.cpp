#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap010)

const MtDTI* aCap010::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap010::vf30() {
    return aCapcom::vf30();
}

void aCap010::vf34() {
    aCapcom::vf34();
}

void aCap010::vf38() {
    aCapcom::vf38();
}

void aCap010::vf3C() {
    aCapcom::vf3C();
}

const char* aCap010::vf40() const {
    return DAT_008ab668;
}

} // namespace mercs
