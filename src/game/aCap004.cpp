#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap004)

const MtDTI* aCap004::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap004::vf30() {
    return aCapcom::vf30();
}

void aCap004::vf34() {
    aCapcom::vf34();
}

void aCap004::vf38() {
    aCapcom::vf38();
}

void aCap004::vf3C() {
    aCapcom::vf3C();
}

const char* aCap004::vf40() const {
    return DAT_008ab608;
}

} // namespace mercs
