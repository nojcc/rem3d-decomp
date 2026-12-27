#include "game/cMerceGarradorState.h"
#include "game/uMerceEnemy.h"

namespace mercs {

MtVector3 cMerceGarradorState::FUN_0051cf98(uMerceEnemy* enemy) {
    MtVector3 look;
    if (unk14) {
        Unk005e41f4& follow = enemy->unkE88;
        follow.FUN_005e41f4(true);
        follow.unk230 = unk18;
        look = follow.getUnk220();
    } else {
        enemy->unkE88.FUN_005e41f4(false);
        look = unk18;
    }
    enemy->unk1260 = look;
    enemy->FUN_004f87e0(look, 0);
    return look;
}

} // namespace mercs
