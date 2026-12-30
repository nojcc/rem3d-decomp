#ifndef GAME_U_WP_MINE_H
#define GAME_U_WP_MINE_H

#include "game/uWeapon.h"

namespace mercs {

// The mines the players set.
class uWpMine : public uWeapon {
    MT_CLASS(uWpMine)

    uWpMine() {
    }
    virtual ~uWpMine();
};

} // namespace mercs

#endif
