#ifndef GAME_U_MERCE_CHICKEN_THINK_H
#define GAME_U_MERCE_CHICKEN_THINK_H

#include "game/uMerceThink.h"

namespace mercs {

class uMerceChickenThink : public uMerceThink {
    MT_CLASS(uMerceChickenThink)

    virtual void vf5C();

    char unk68[0x48];
};

} // namespace mercs

#endif
