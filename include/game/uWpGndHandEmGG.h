#ifndef GAME_U_WP_GND_HAND_EM_GG_H
#define GAME_U_WP_GND_HAND_EM_GG_H

#include "game/uWeapon.h"

namespace mercs {

// Probably another hand grenade of the enemies.
class uWpGndHandEmGG : public uWeapon {
    MT_CLASS(uWpGndHandEmGG)

    uWpGndHandEmGG() {
    }
    virtual ~uWpGndHandEmGG();
};

} // namespace mercs

#endif
