#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap005)

const MtDTI* aCap005::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap005::vf30() {
    return aCapcom::vf30();
}

void aCap005::vf34() {
    aCapcom::vf34();
}

void aCap005::vf38() {
    aCapcom::vf38();
}

void aCap005::vf3C() {
    aCapcom::vf3C();
}

const char* aCap005::vf40() const {
    return DAT_008ab618;
}

} // namespace mercs
