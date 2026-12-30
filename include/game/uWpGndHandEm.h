#ifndef GAME_U_WP_GND_HAND_EM_H
#define GAME_U_WP_GND_HAND_EM_H

#include "game/uWeapon.h"

namespace mercs {

// Probably the enemies' hand grenade.
class uWpGndHandEm : public uWeapon {
    MT_CLASS(uWpGndHandEm)

    uWpGndHandEm() {
    }
    virtual ~uWpGndHandEm();
};

} // namespace mercs

#endif
