#ifndef GAME_U_IT_BULLET_EXP_H
#define GAME_U_IT_BULLET_EXP_H

#include "game/uItem.h"

namespace mercs {

// Probably the ammunition of explosive shots.
class uItBulletExp : public uItem {
    MT_CLASS(uItBulletExp)

    virtual ~uItBulletExp();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
