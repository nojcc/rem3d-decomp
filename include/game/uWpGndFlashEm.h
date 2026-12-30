#ifndef GAME_U_WP_GND_FLASH_EM_H
#define GAME_U_WP_GND_FLASH_EM_H

#include "game/uWeapon.h"

namespace mercs {

// Probably the enemies' flash grenade.
class uWpGndFlashEm : public uWeapon {
    MT_CLASS(uWpGndFlashEm)

    uWpGndFlashEm() {
    }
    virtual ~uWpGndFlashEm();
};

} // namespace mercs

#endif
