#ifndef GAME_C_MERCE_BUI_KICHWA_STATE_NET_H
#define GAME_C_MERCE_BUI_KICHWA_STATE_NET_H

#include "engine/MtObject.h"
#include "game/UnkHalf.h"

namespace mercs {

// What a state of the BuiKichwa is entered with.
class cMerceBuiKichwaStateBaseNet : public MtObject {
    MT_CLASS(cMerceBuiKichwaStateBaseNet)

    virtual void vf10(MtPropertyList* list);

    UnkHalfVector3 unk04; // probably where the enemy is to go
    UnkHalf unk0A;        // probably the direction to face
    bool unk0C;
};

} // namespace mercs

#endif
