#ifndef GAME_C_PLAYER_ACTION_OFFSET_H
#define GAME_C_PLAYER_ACTION_OFFSET_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"

namespace mercs {

// Probably where the actions of the player's kind put the player.
class cPlayerActionOffset : public MtObject {
    MT_CLASS(cPlayerActionOffset)

    virtual void vf10(MtPropertyList* list);

    const MtVector3* unk04; // probably one offset for each action
};

} // namespace mercs

#endif
