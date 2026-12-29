#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap014)

const MtDTI* aCap014::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap014::vf30() {
    return aCapcom::vf30();
}

void aCap014::vf34() {
    aCapcom::vf34();
}

void aCap014::vf38() {
    aCapcom::vf38();
}

void aCap014::vf3C() {
    aCapcom::vf3C();
}

const char* aCap014::vf40() const {
    return DAT_008ab6a8;
}

} // namespace mercs
