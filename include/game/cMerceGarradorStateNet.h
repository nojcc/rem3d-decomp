#ifndef GAME_C_MERCE_GARRADOR_STATE_NET_H
#define GAME_C_MERCE_GARRADOR_STATE_NET_H

#include "engine/MtObject.h"
#include "game/UnkHalf.h"
#include "game/UnkNoise.h"

namespace mercs {

// What a state of the Garrador is entered with, and what its thinking shares with the other players.
class cMerceGarradorStateBaseNet : public MtObject {
    MT_CLASS(cMerceGarradorStateBaseNet)

    // A position as it is sent. The name is ours.
    struct NetPosition : UnkHalfVector3 {
        MtVector3 FUN_007055b8() const;
        NetPosition& FUN_00544264(const MtVector3& v);
    };

    // An UnkNoise as it is sent. The name is ours.
    struct PackedNoise {
        PackedNoise& FUN_0054437c(const UnkNoise& noise); // packs it
        UnkNoise FUN_007056e0() const;                    // unpacks it

        s8 unk00;
        UnkHalf x, y, z; // where the noise is
    };

    virtual void vf10(MtPropertyList* list);

    NetPosition unk04; // probably where the enemy is
    UnkHalf unk0A;     // probably the direction it faces
    NetPosition unk0C; // probably where it is to go
    PackedNoise unk12; // where it goes and how much it hates
    PackedNoise unk1A; // the noise it last went for
    bool unk22;
};

// What it is entered with after a critical hit.
class cMerceGarradorStateCriticalHitNet : public cMerceGarradorStateBaseNet {
    MT_CLASS(cMerceGarradorStateCriticalHitNet)

    virtual void vf10(MtPropertyList* list);

    u32 unk24; // probably the serial ID of its target
};

} // namespace mercs

#endif
