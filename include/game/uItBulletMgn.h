#ifndef GAME_U_IT_BULLET_MGN_H
#define GAME_U_IT_BULLET_MGN_H

#include "game/uItem.h"

namespace mercs {

// Probably the magnums' ammunition.
class uItBulletMgn : public uItem {
    MT_CLASS(uItBulletMgn)

    virtual ~uItBulletMgn();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
