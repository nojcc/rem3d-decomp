#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap013)

const MtDTI* aCap013::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap013::vf30() {
    return aCapcom::vf30();
}

void aCap013::vf34() {
    aCapcom::vf34();
}

void aCap013::vf38() {
    aCapcom::vf38();
}

void aCap013::vf3C() {
    aCapcom::vf3C();
}

const char* aCap013::vf40() const {
    return DAT_008ab698;
}

} // namespace mercs
