#ifndef GAME_U_WP_SHOT_GUN_H
#define GAME_U_WP_SHOT_GUN_H

#include "game/uWeapon.h"

extern const s32 DAT_00814fc0[3];

namespace mercs {

class uWpShotGun : public uWeapon {
    MT_CLASS(uWpShotGun)

    virtual ~uWpShotGun() {
    }
    // For a weapon that spreads: how many shots uPlayer::FUN_005879cc fires around the first one. Probably pellets.
    virtual s32 vf10C();
};

} // namespace mercs

#endif
