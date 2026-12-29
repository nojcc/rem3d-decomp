#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap002)

const MtDTI* aCap002::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap002::vf30() {
    return aCapcom::vf30();
}

void aCap002::vf34() {
    aCapcom::vf34();
}

void aCap002::vf38() {
    aCapcom::vf38();
}

void aCap002::vf3C() {
    aCapcom::vf3C();
}

const char* aCap002::vf40() const {
    return DAT_008ab5e8;
}

} // namespace mercs
