#ifndef GAME_U_WP_GND_HAND_H
#define GAME_U_WP_GND_HAND_H

#include "game/uWeapon.h"

namespace mercs {

// The hand grenade.
class uWpGndHand : public uWeapon {
    MT_CLASS(uWpGndHand)

    uWpGndHand() {
    }
    virtual ~uWpGndHand();
};

} // namespace mercs

#endif
