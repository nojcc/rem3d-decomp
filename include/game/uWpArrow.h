#ifndef GAME_U_WP_ARROW_H
#define GAME_U_WP_ARROW_H

#include "game/uWpBullet.h"

namespace mercs {

// An arrow.
class uWpArrow : public uWpBullet {
    MT_CLASS(uWpArrow)

    virtual ~uWpArrow();
};

} // namespace mercs

#endif
