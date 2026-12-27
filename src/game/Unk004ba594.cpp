#include "engine/sPad.h"
#include "game/Unk004ba594.h"
#include "game/sGameConfig.h"

extern template class MtSingleton<mercs::sGameConfig>;

namespace mercs {

void Unk004ba594::FUN_004ba594() {
    unk04 = sGameConfig::getInstance()->mControls[0].unk08;
    unk05 = sPad::mpInstance->FUN_004d3260(0);
    unk06 = sPad::mpInstance->FUN_004d324c(0);
    unk07 = sPad::mpInstance->FUN_004d31f4(0);
    unk08 = sGameConfig::getInstance()->unk24;
    unk09 = sGameConfig::getInstance()->unk25;
    unk0C = sGameConfig::getInstance()->unk28;
    unk10 = sGameConfig::getInstance()->unk2C;
}

} // namespace mercs
