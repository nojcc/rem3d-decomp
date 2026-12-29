#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap012)

const MtDTI* aCap012::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap012::vf30() {
    return aCapcom::vf30();
}

void aCap012::vf34() {
    aCapcom::vf34();
}

void aCap012::vf38() {
    aCapcom::vf38();
}

void aCap012::vf3C() {
    aCapcom::vf3C();
}

const char* aCap012::vf40() const {
    return DAT_008ab688;
}

} // namespace mercs
