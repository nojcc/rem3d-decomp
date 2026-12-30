#ifndef GAME_C_MERCE_GARRADOR_STATE_NET_H
#define GAME_C_MERCE_GARRADOR_STATE_NET_H

#include "engine/MtObject.h"
#include "game/UnkHalf.h"

namespace mercs {

// What a state of the Garrador is entered with. Only the first members are declared.
class cMerceGarradorStateBaseNet : public MtObject {
    MT_CLASS(cMerceGarradorStateBaseNet)

    // A position as it is sent. The name is ours.
    struct NetPosition : UnkHalfVector3 {
        MtVector3 FUN_007055b8() const;
    };

    virtual void vf10(MtPropertyList* list);

    NetPosition unk04;
    UnkHalf unk0A; // probably a direction
    NetPosition unk0C;
    char unk12[0x12];
};

// What it is entered with after a critical hit. Only the size is declared.
class cMerceGarradorStateCriticalHitNet : public cMerceGarradorStateBaseNet {
    MT_CLASS(cMerceGarradorStateCriticalHitNet)

    virtual void vf10(MtPropertyList* list);

    char unk24[4];
};

} // namespace mercs

#endif
