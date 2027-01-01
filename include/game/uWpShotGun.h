#ifndef GAME_U_WP_SHOT_GUN_H
#define GAME_U_WP_SHOT_GUN_H

#include "game/uWeapon.h"

// Probably how many pellets a shot has, for the kinds of shot. Only declared: the values are the game's data.
extern const s32 DAT_00814fc0[3];

namespace mercs {

// A weapon that fires several pellets at once. Only the virtual function used is declared of its own.
class uWpShotGun : public uWeapon {
    MT_CLASS(uWpShotGun)

    uWpShotGun() {
    }
    virtual ~uWpShotGun() {
    }
    virtual s32 vf10C(); // probably how many pellets a shot has
};

} // namespace mercs

#endif
