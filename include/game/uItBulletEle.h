#ifndef GAME_U_IT_BULLET_ELE_H
#define GAME_U_IT_BULLET_ELE_H

#include "game/uItem.h"

namespace mercs {

// Probably the ammunition of electric shots.
class uItBulletEle : public uItem {
    MT_CLASS(uItBulletEle)

    virtual ~uItBulletEle();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
