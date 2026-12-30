#ifndef GAME_U_WP_BULLET_H
#define GAME_U_WP_BULLET_H

#include "game/sCharaBase.h"
#include "game/uWeapon.h"

namespace mercs {

// The base of the weapons that are shot or thrown.
class uWpBullet : public uWeapon {
    MT_CLASS(uWpBullet)

    uWpBullet() {
        sCharaBase::getInstance()->FUN_004ecbec(&unkC9C);
    }
    virtual ~uWpBullet();
};

} // namespace mercs

#endif
