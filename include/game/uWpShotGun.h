#ifndef GAME_U_WP_SHOT_GUN_H
#define GAME_U_WP_SHOT_GUN_H

#include "game/uWeapon.h"

namespace mercs {

// A weapon that fires several pellets at once. Only the virtual function used is declared of its own.
class uWpShotGun : public uWeapon {
    MT_CLASS(uWpShotGun)

    virtual s32 vf10C() const; // probably how many pellets a shot has
};

} // namespace mercs

#endif
