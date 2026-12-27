#ifndef GAME_U_MERCE_POPOKARIMU_H
#define GAME_U_MERCE_POPOKARIMU_H

#include "game/uMerceEnemy.h"

namespace mercs {

class uMercePopokarimu : public uMerceEnemy {
    MT_CLASS(uMercePopokarimu)

    void FUN_005131a0();

    u8 unk1384;
    f32 unk1388; // probably how long it still waits
    char unk138C[4];
    f32 unk1390;
    char unk1394[0x14];
    MtVector3 unk13A8; // the scale it has outside a warp
};

} // namespace mercs

#endif
