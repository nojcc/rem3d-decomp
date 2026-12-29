#include "game/cOptionMerceParameter.h"
#include "engine/sLtSound.h"
#include "game/sGameConfig.h"
#include "game/sSoundManager.h"

extern template class MtSingleton<mercs::sGameConfig>;
extern template class MtSingleton<mercs::sSoundManager>;

namespace mercs {

void cOptionMerceParameter::FUN_004ba620(bool slow) {
    sGameConfig::getInstance()->setUnk28(unk0C);
    sGameConfig::getInstance()->setUnk2C(unk10);
    if (slow) {
        sLtSound::mpInstance->FUN_006893a4(getUnk0C() * 0.32f, false);
    } else {
        sLtSound::mpInstance->FUN_006893a4(getUnk0C(), false);
    }
    sSoundManager::getInstance()->FUN_005ab960(unk10 * 0.05f, 0.0f);
}

} // namespace mercs
