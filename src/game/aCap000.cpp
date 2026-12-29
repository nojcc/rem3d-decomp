#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap000)

const MtDTI* aCap000::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap000::vf30() {
    return aCapcom::vf30();
}

void aCap000::vf34() {
    aCapcom::vf34();
}

void aCap000::vf38() {
    aCapcom::vf38();
}

void aCap000::vf3C() {
    aCapcom::vf3C();
}

const char* aCap000::vf40() const {
    return DAT_008ab5c8;
}

} // namespace mercs
