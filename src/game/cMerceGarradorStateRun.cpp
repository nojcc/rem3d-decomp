#include "game/cMerceGarradorState.h"
#include "game/uMerceEnemy.h"

namespace mercs {

void cMerceGarradorStateRun::vf2C(uCharaBase* chara) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    chara->FUN_004fafc8(FUN_0051cf98(enemy));
    MtVector3 pos(chara->unkB0.v[3].x, chara->unkB0.v[3].y, chara->unkB0.v[3].z);
    if (unk14) {
        if ((unk18 - pos).lengthSq() < 40000.0f) {
            enemy->unk1150 = 1;
        }
    }
}

} // namespace mercs
