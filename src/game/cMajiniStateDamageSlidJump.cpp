#include "game/cMajiniStateDamageSlidJump.h"
#include "game/uMajini.h"

namespace mercs {

// 00542ed0.
#ifdef NON_MATCHING
void cMajiniStateDamageSlidJump::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uMajini* majini = static_cast<uMajini*>(chara);
    if (majini) {
        majini->setUnk1194(0);
    }
    unk10 = arg;
    majini->unk1478.FUN_00501774(false, -1.0f);
    u32 frames = static_cast<const Param*>(param)->unk08;
    majini->vf64(0x346, 4, 10.0f, frames, 1.0f);
    majini->unk1410 |= 0x400;
    majini->unk1194 |= 0x45;
    unk18 = majini->mPos.y;
}
#endif

} // namespace mercs
