#ifndef GAME_U_MERCE_POPOKARIMU_H
#define GAME_U_MERCE_POPOKARIMU_H

#include "game/uMerceEnemy.h"

namespace mercs {

class uMercePopokarimu : public uMerceEnemy {
    MT_CLASS(uMercePopokarimu)

    void FUN_005131a0();
    bool FUN_005130a0();                     // probably whether something is above it
    bool FUN_00514100(const MtVector3& pos); // probably whether the way there is clear
    bool FUN_00514320();
    bool FUN_00514428(const MtVector3& pos);
    void FUN_00513190();       // sets unk1394 to 7
    void FUN_005133b4(u32 no); // probably moves it to place no of seven

    s8 unk1384;
    f32 unk1388; // probably how long it still waits
    f32 unk138C;
    f32 unk1390; // probably the time it cannot grab again
    u32 unk1394; // probably the place it warps to
    bool unk1398;
    char unk1399[0xf];
    MtVector3 unk13A8; // the scale it has outside a warp
};

} // namespace mercs

#endif
