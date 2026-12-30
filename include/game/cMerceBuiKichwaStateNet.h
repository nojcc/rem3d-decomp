#ifndef GAME_C_MERCE_BUI_KICHWA_STATE_NET_H
#define GAME_C_MERCE_BUI_KICHWA_STATE_NET_H

#include "engine/MtObject.h"
#include "game/UnkHalf.h"

namespace mercs {

// What a state of the BuiKichwa is entered with.
class cMerceBuiKichwaStateBaseNet : public MtObject {
    MT_CLASS(cMerceBuiKichwaStateBaseNet)

    // A position as it is sent. The name is ours.
    struct NetPosition : UnkHalfVector3 {
        MtVector3 FUN_00706454() const;
        NetPosition& FUN_00548e0c(const MtVector3& v);
    };

    virtual void vf10(MtPropertyList* list);

    NetPosition unk04; // probably where the enemy is to go
    UnkHalf unk0A;     // probably the direction to face
    bool unk0C;
};

} // namespace mercs

#endif
