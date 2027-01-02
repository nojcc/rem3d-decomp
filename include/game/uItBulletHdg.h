#ifndef GAME_U_IT_BULLET_HDG_H
#define GAME_U_IT_BULLET_HDG_H

#include "game/uItem.h"

namespace mercs {

// Probably the handguns' ammunition.
class uItBulletHdg : public uItem {
    MT_CLASS(uItBulletHdg)

    virtual ~uItBulletHdg();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
