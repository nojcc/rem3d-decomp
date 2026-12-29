#include "game/aMercenaries.h"

#include "engine/cResource.h"
#include "game/cMerceStageStateParam.h"
#include "game/sMission.h"
#include "game/sSoundManager.h"

extern template class MtSingleton<mercs::sMission>;
extern template class MtSingleton<mercs::sSoundManager>;

namespace mercs {

MtObject* aMercenaries::MyDTI::newInstance() const {
    return 0;
}

#ifdef NON_MATCHING
// 8 words off (19 words for 20): the original computes mFlowStateManager's address from this again for the
// store of unk14.
aMercenaries::aMercenaries() : unk1A4(0), unk1A8(0) {
    mFlowStateManager.FUN_004e43fc(DAT_008ab7f0, 7);
    mFlowStateManager.unk14 = dtiOf<cMerceStageStateParam>();
}
#endif

aMercenaries::~aMercenaries() {
}

void aMercenaries::vf34() {
    sSoundManager::getInstance()->FUN_005ab2fc(vf50(), 0, 0);
}

void aMercenaries::vf38() {
}

void aMercenaries::vf3C() {
    releaseResource(unk1A4);
    unk1A8 = 0;
    sMission::getInstance()->FUN_005df3e4();
}

} // namespace mercs
