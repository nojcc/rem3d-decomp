#ifndef GAME_U_WEAPON_H
#define GAME_U_WEAPON_H

#include "game/cCharaEffect.h"
#include "game/uItem.h"

namespace mercs {

class uWeapon : public uItem {
    MT_CLASS(uWeapon)

    s32 FUN_0058b810();                                                  // probably how many it can hold
    void FUN_0058c74c(u32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5); // probably sets a motion
    // Probably set the weapon off for its owner: thrown at a place in a direction. The arguments' types but the
    // owner's are not certain.
    void FUN_0058d2d8(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir);
    void FUN_0058e6c4(uCharaBase* owner); // probably makes it the owner's
    void FUN_0058f55c(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir, u32 arg);

    u32 unkE30; // flags
    u32 unkE34; // flags
    char unkE38[0x25];
    u8 unkE5D; // probably set for one that never runs out
    char unkE5E[0x122];
    cCharaEffect::Handle unkF80;
    cCharaEffect::Handle unkF88;
    char unkF90[0x78];
};

} // namespace mercs

#endif
