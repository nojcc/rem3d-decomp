#ifndef GAME_U_IT_BULLET_FLH_H
#define GAME_U_IT_BULLET_FLH_H

#include "game/uItem.h"

namespace mercs {

// Probably the ammunition of flash shots.
class uItBulletFlh : public uItem {
    MT_CLASS(uItBulletFlh)

    virtual ~uItBulletFlh();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
