#include "game/cMerceGatlinggunState.h"
#include "game/cMerceGatlinggunStateNet.h"
#include "game/uMerceEnemy.h"

namespace mercs {

void cMerceGatlinggunStateTurn::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMerceState::vf18(chara, arg, param);
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    const cMerceGatlinggunStateBaseNet* packed = static_cast<const cMerceGatlinggunStateBaseNet*>(param);
    unk10 = enemy;
    unk14 = false;
    MtVector3 pos = packed->unk04.FUN_00707650();
    enemy->unk1128 = pos;
    unk10->setUnk1124(packed->FUN_00707778());
    unk10->FUN_004f7e14(0, 75, 10.0f, 0.0f, 1.0f, 0);
}

} // namespace mercs
