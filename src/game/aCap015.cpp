#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap015)

const MtDTI* aCap015::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap015::vf30() {
    return aCapcom::vf30();
}

void aCap015::vf34() {
    aCapcom::vf34();
}

void aCap015::vf38() {
    aCapcom::vf38();
}

void aCap015::vf3C() {
    aCapcom::vf3C();
}

const char* aCap015::vf40() const {
    return DAT_008ab6b8;
}

} // namespace mercs
