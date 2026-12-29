#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap006)

const MtDTI* aCap006::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap006::vf30() {
    return aCapcom::vf30();
}

void aCap006::vf34() {
    aCapcom::vf34();
}

void aCap006::vf38() {
    aCapcom::vf38();
}

void aCap006::vf3C() {
    aCapcom::vf3C();
}

const char* aCap006::vf40() const {
    return DAT_008ab628;
}

} // namespace mercs
