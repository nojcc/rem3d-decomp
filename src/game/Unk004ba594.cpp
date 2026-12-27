#include "game/Unk004ba594.h"
#include "game/Unk008d5838.h"

namespace mercs {

void Unk004ba594::FUN_004ba594() {
    unk04 = Unk008d5838::getInstance()->unk20;
    unk05 = DAT_008be800->FUN_004d3260(0);
    unk06 = DAT_008be800->FUN_004d324c(0);
    unk07 = DAT_008be800->FUN_004d31f4(0);
    unk08 = Unk008d5838::getInstance()->unk24;
    unk09 = Unk008d5838::getInstance()->unk25;
    unk0C = Unk008d5838::getInstance()->unk28;
    unk10 = Unk008d5838::getInstance()->unk2C;
}

} // namespace mercs
