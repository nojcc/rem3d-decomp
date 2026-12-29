#ifndef GAME_U_WEAPON_H
#define GAME_U_WEAPON_H

#include "game/uItem.h"

namespace mercs {

class uWeapon : public uItem {
    MT_CLASS(uWeapon)

    s32 FUN_0058b810();                                                  // probably how many it can hold
    void FUN_0058c74c(u32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5); // probably sets a motion

    u32 unkE30; // flags
    char unkE34[0x29];
    u8 unkE5D; // probably set for one that never runs out
    char unkE5E[0x1aa];
};

} // namespace mercs

#endif
