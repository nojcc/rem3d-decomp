#include "game/uMerceChicken.h"

namespace mercs {

cMerceChickenStateBaseNet* uMerceChicken::FUN_005058d8() {
    MtVector3 pos = getUnk1128();
    cMerceChickenStateBaseNet* net = &unk14E4;
    net->unk04.FUN_00540650(pos);
    f32 direction = unk1124;
    net->unk0A.set(direction);
    return net;
}

} // namespace mercs
