#include "game/cMercePunisherStateAtkHangTate.h"
#include "game/uMercePunisher.h"
#include "game/uPlayer.h"

namespace mercs {

#ifdef NON_MATCHING
// 005556f8. The original keeps the zero in r6 and arg in r7; this code has them the other way round.
void cMercePunisherStateAtkHangTate::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uMercePunisher* enemy = static_cast<uMercePunisher*>(chara);
    uPlayer* drawer = enemy->unk1384;
    unk28 = 0;
    unk29 = 0;
    FUN_0051d1b0(enemy, &unk2C);
    enemy->FUN_004f9cec(5, 1, true);
    enemy->vf104();
    unk2A = 0;
    enemy->FUN_004f8efc();
    drawer->FUN_00583a80(this);
    enemy->FUN_004f9c58();
    unk30 = arg != 0;
}
#endif

} // namespace mercs
