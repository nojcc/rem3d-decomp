#ifndef GAME_U_MOUTH_H
#define GAME_U_MOUTH_H

#include "game/uPlaga.h"

namespace mercs {

class uMouth : public uPlaga {
    MT_CLASS(uMouth)

    uMouth() {
    }
    virtual Unk004e8b24List vf70() const;
    virtual void vf8C();
};

} // namespace mercs

#endif
