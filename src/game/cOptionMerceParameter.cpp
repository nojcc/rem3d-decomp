#include "game/cOptionMerceParameter.h"
#include "engine/Unk0068d00c.h"
#include "game/Unk005ab960.h"
#include "game/sGameConfig.h"

extern template class MtSingleton<mercs::sGameConfig>;
extern template class MtSingleton<mercs::Unk005ab960>;

namespace mercs {

void cOptionMerceParameter::FUN_004ba620(bool slow) {
    sGameConfig::getInstance()->setUnk28(unk0C);
    sGameConfig::getInstance()->setUnk2C(unk10);
    if (slow) {
        DAT_008be7e0->FUN_006893a4(getUnk0C() * 0.32f, false);
    } else {
        DAT_008be7e0->FUN_006893a4(getUnk0C(), false);
    }
    Unk005ab960::getInstance()->FUN_005ab960(unk10 * 0.05f, 0.0f);
}

} // namespace mercs
