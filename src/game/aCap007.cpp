#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap007)

const MtDTI* aCap007::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap007::vf30() {
    return aCapcom::vf30();
}

void aCap007::vf34() {
    aCapcom::vf34();
}

void aCap007::vf38() {
    aCapcom::vf38();
}

void aCap007::vf3C() {
    aCapcom::vf3C();
}

const char* aCap007::vf40() const {
    return DAT_008ab638;
}

} // namespace mercs
