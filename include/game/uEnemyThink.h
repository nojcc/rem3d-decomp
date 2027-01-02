#ifndef GAME_U_ENEMY_THINK_H
#define GAME_U_ENEMY_THINK_H

#include "engine/cUnit.h"

namespace mercs {

class cCharaStateManager;

// Probably what drives a character.
class uCallThink : public cUnit {
    MT_CLASS(uCallThink)

    uCallThink();
    virtual ~uCallThink();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf3C();

    cCharaStateManager* stateManger; // the manager it drives; the game's spelling
    u8 unk34;                        // property mThinkMode, listed as a number of four bytes: probably an enum
    char unk35[3];
};

class uEnemyThink : public uCallThink {
    MT_CLASS(uEnemyThink)

    uEnemyThink();
    virtual ~uEnemyThink();
    virtual void vf10(MtPropertyList* list);
};

} // namespace mercs

#endif
