#ifndef GAME_C_PLAYER_ACTION_OFFSET_H
#define GAME_C_PLAYER_ACTION_OFFSET_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"

namespace mercs {

class uPlayer;

// Probably where the actions of the player's kind put the player.
class cPlayerActionOffset : public MtObject {
    MT_CLASS(cPlayerActionOffset)

    cPlayerActionOffset();
    virtual void vf10(MtPropertyList* list);

    // Probably the offset of one of the player's actions.
    static const MtVector3& FUN_0051d7a4(uPlayer* player, u32 no);
    // The entry of unk04 of that number, or zero while there are none.
    const MtVector3& FUN_0051d7ac(u32 no);

    const MtVector3* unk04; // probably one offset for each action
};

} // namespace mercs

#endif
