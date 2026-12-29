#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap003)

const MtDTI* aCap003::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap003::vf30() {
    return aCapcom::vf30();
}

void aCap003::vf34() {
    aCapcom::vf34();
}

void aCap003::vf38() {
    aCapcom::vf38();
}

void aCap003::vf3C() {
    aCapcom::vf3C();
}

const char* aCap003::vf40() const {
    return DAT_008ab5f8;
}

} // namespace mercs
