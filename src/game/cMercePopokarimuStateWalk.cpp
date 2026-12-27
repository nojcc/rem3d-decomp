#include "game/cMercePopokarimuStateWalk.h"
#include "game/uMercePopokarimu.h"

namespace mercs {

#ifdef NON_MATCHING
void cMercePopokarimuStateWalk::vf18(uCharaBase* chara, u32 arg, const void* param) {
    cMercePopokarimuState::vf18(chara, arg, param);
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unk1154 = 2;
    if (enemy->mMotion[0].mMotionNo != 1) {
        enemy->vf64(1, 0, 0.0f, 0.0f, enemy->unk1244 * enemy->unk1248);
    }
    enemy->unk1390 = DAT_008ac6f0;
    if (unk0D) {
        enemy->unkE88.FUN_005e3fe8(unk10, false, 80.0f, 4.5f);
        enemy->unkE88.FUN_005e41f4(false);
    }
    enemy->FUN_004fb548(9, 1);
}
#endif

} // namespace mercs
