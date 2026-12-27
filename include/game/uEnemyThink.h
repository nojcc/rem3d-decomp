#ifndef GAME_U_ENEMY_THINK_H
#define GAME_U_ENEMY_THINK_H

#include "engine/cUnit.h"

namespace mercs {

class uCallThink : public cUnit {
    MT_CLASS(uCallThink)

    char unk30[8];
};

class uEnemyThink : public uCallThink {
    MT_CLASS(uEnemyThink)
};

} // namespace mercs

#endif
