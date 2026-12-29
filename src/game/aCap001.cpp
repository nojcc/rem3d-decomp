#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap001)

const MtDTI* aCap001::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap001::vf30() {
    return aCapcom::vf30();
}

void aCap001::vf34() {
    aCapcom::vf34();
}

void aCap001::vf38() {
    aCapcom::vf38();
}

void aCap001::vf3C() {
    aCapcom::vf3C();
}

const char* aCap001::vf40() const {
    return DAT_008ab5d8;
}

} // namespace mercs
