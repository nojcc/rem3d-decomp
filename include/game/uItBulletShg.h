#ifndef GAME_U_IT_BULLET_SHG_H
#define GAME_U_IT_BULLET_SHG_H

#include "game/uItem.h"

namespace mercs {

// Probably the shotguns' ammunition.
class uItBulletShg : public uItem {
    MT_CLASS(uItBulletShg)

    virtual ~uItBulletShg();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
