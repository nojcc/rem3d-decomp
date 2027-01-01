#ifndef GAME_U_IT_BULLET_RLF_H
#define GAME_U_IT_BULLET_RLF_H

#include "game/uItem.h"

namespace mercs {

// Probably the rifles' ammunition.
class uItBulletRlf : public uItem {
    MT_CLASS(uItBulletRlf)

    virtual ~uItBulletRlf();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
