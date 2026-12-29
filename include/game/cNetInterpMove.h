#ifndef GAME_C_NET_INTERP_MOVE_H
#define GAME_C_NET_INTERP_MOVE_H

#include "engine/MtObject.h"

namespace mercs {

// Nothing of it is declared yet but its registered size, 0x88.
class cNetInterpMove : public MtObject {
    MT_CLASS(cNetInterpMove)

    virtual ~cNetInterpMove();

    u8 unk04[0x84];
};

} // namespace mercs

#endif
