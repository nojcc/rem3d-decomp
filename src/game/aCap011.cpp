#include "game/aCapcom.h"

#include "game/aCapArea.h"

namespace mercs {

MT_NEW_INSTANCE(aCap011)

const MtDTI* aCap011::vf28() {
    return dtiOf<aCapArea>();
}

bool aCap011::vf30() {
    return aCapcom::vf30();
}

void aCap011::vf34() {
    aCapcom::vf34();
}

void aCap011::vf38() {
    aCapcom::vf38();
}

void aCap011::vf3C() {
    aCapcom::vf3C();
}

const char* aCap011::vf40() const {
    return DAT_008ab678;
}

} // namespace mercs
