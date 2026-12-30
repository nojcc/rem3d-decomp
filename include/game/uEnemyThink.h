#ifndef GAME_U_ENEMY_THINK_H
#define GAME_U_ENEMY_THINK_H

#include "engine/cUnit.h"

namespace mercs {

class uCallThink : public cUnit {
    MT_CLASS(uCallThink)

    uCallThink();
    virtual void vf3C();

    char unk30[4];
    u8 unk34;
    char unk35[3];
};

class uEnemyThink : public uCallThink {
    MT_CLASS(uEnemyThink)
};

} // namespace mercs

#endif
