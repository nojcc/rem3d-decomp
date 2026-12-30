#ifndef GAME_C_MERCE_CHICKEN_STATE_NET_H
#define GAME_C_MERCE_CHICKEN_STATE_NET_H

#include "engine/MtObject.h"
#include "game/UnkHalf.h"

namespace mercs {

// What a state of the chicken is entered with.
class cMerceChickenStateBaseNet : public MtObject {
    MT_CLASS(cMerceChickenStateBaseNet)

    // A position as it is sent. The name is ours.
    struct NetPosition : UnkHalfVector3 {
        MtVector3 FUN_007048c8() const;
        NetPosition& FUN_00540650(const MtVector3& v);
    };

    virtual void vf10(MtPropertyList* list);

    NetPosition unk04; // probably where the chicken is
    UnkHalf unk0A;     // probably the direction it faces
};

} // namespace mercs

#endif
