#ifndef GAME_U_IT_BULLET_MHG_H
#define GAME_U_IT_BULLET_MHG_H

#include "game/uItem.h"

namespace mercs {

// Probably the machine guns' ammunition.
class uItBulletMhg : public uItem {
    MT_CLASS(uItBulletMhg)

    virtual ~uItBulletMhg();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
