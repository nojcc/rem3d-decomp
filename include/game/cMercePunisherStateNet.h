#ifndef GAME_C_MERCE_PUNISHER_STATE_NET_H
#define GAME_C_MERCE_PUNISHER_STATE_NET_H

#include "engine/MtObject.h"
#include "game/UnkHalf.h"

namespace mercs {

// What a state of the Punisher is entered with.
class cMercePunisherStateBaseNet : public MtObject {
    MT_CLASS(cMercePunisherStateBaseNet)

    // A position as it is sent. The name is ours.
    struct NetPosition : UnkHalfVector3 {
        MtVector3 FUN_00705ce4() const;
        NetPosition& FUN_00545ae0(const MtVector3& v);
    };

    virtual void vf10(MtPropertyList* list);

    NetPosition unk04; // probably where the enemy is
    UnkHalf unk0A;     // probably the direction it faces
    bool unk0C;        // probably whether the way is used
};

} // namespace mercs

#endif
