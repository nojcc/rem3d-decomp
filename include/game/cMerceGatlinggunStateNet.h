#ifndef GAME_C_MERCE_GATLINGGUN_STATE_NET_H
#define GAME_C_MERCE_GATLINGGUN_STATE_NET_H

#include "engine/MtObject.h"
#include "game/UnkHalf.h"

namespace mercs {

// What a state of the man with the gatling gun is entered with.
class cMerceGatlinggunStateBaseNet : public MtObject {
    MT_CLASS(cMerceGatlinggunStateBaseNet)

    // A position as it is sent. The name is ours.
    struct NetPosition : UnkHalfVector3 {
        MtVector3 FUN_00707650() const;
        NetPosition& FUN_0054eafc(const MtVector3& v);
    };

    virtual void vf10(MtPropertyList* list);
    f32 FUN_00707778() const; // the direction unpacked

    NetPosition unk04; // probably where the enemy is
    UnkHalf unk0A;     // probably the direction to face
    bool unk0C;
};

// What the damage state is entered with.
class cMerceGatlinggunStateDamageNet : public MtObject {
    MT_CLASS(cMerceGatlinggunStateDamageNet)

    virtual void vf10(MtPropertyList* list);

    u8 unk04; // probably how he was hit
    u8 unk05; // probably the players who have to be told
    u8 unk06;
};

} // namespace mercs

#endif
