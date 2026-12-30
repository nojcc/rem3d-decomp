#ifndef GAME_U_WP_GND_FLASH_H
#define GAME_U_WP_GND_FLASH_H

#include "game/uWeapon.h"

namespace mercs {

// The flash grenade.
class uWpGndFlash : public uWeapon {
    MT_CLASS(uWpGndFlash)

    uWpGndFlash() {
    }
    virtual ~uWpGndFlash();
};

} // namespace mercs

#endif
