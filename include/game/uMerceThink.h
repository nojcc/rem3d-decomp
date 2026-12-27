#ifndef GAME_U_MERCE_THINK_H
#define GAME_U_MERCE_THINK_H

#include "game/uEnemyThink.h"

namespace mercs {

class uMerceThink : public uEnemyThink {
    MT_CLASS(uMerceThink)

    char unk38[0x10];
    f32 unk48; // probably the time spent on the current action
    char unk4C[0x1c];
};

} // namespace mercs

#endif
