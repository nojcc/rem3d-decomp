#include "demo/ClosedState.h"
#include "demo/uPlayer.h"

namespace app {

void ClosedState::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uPlayer* player = static_cast<uPlayer*>(chara);
    Unk003de218* part = player->unkD14;
    part->unk04 = 2;
    part->FUN_003de218();
    part->unk10 = 0;
    player->vf64(0, 0, 0.0f, 0.0f, 1.0f);
    FUN_003f39a4(0);
    DAT_008be7b0->FUN_00461768(player, 1);
    player->unkD00->FUN_0045d9b4(false);
    player->unkCF4->FUN_00459334(false, 0.0f);
    player->unkD60->setUnk0C(true);
    player->unkD64->FUN_003bd220(true);
    player->FUN_00429a68();
}

} // namespace app
