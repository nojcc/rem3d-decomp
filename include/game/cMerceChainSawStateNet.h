#ifndef GAME_C_MERCE_CHAIN_SAW_STATE_NET_H
#define GAME_C_MERCE_CHAIN_SAW_STATE_NET_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"

namespace mercs {

// What a state of the chainsaw Majini is entered with.
class cMerceChainSawStateBaseNet : public MtObject {
    MT_CLASS(cMerceChainSawStateBaseNet)

    virtual void vf10(MtPropertyList* list);

    MtVector3 unk08; // probably where the target is
    f32 unk18;       // probably the direction to face
    bool unk1C;
};

// What an attack state is entered with.
class cMerceChainSawStateAttackNet : public cMerceChainSawStateBaseNet {
    MT_CLASS(cMerceChainSawStateAttackNet)

    virtual void vf10(MtPropertyList* list);

    bool unk1D;
};

// What a damage state is entered with.
class cMerceChainSawStateDamageNet : public MtObject {
    MT_CLASS(cMerceChainSawStateDamageNet)

    virtual void vf10(MtPropertyList* list);

    bool unk04;
};

} // namespace mercs

#endif
