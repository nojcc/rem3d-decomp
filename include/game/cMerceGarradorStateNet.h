#ifndef GAME_C_MERCE_GARRADOR_STATE_NET_H
#define GAME_C_MERCE_GARRADOR_STATE_NET_H

#include "engine/MtObject.h"

namespace mercs {

// What a state of the Garrador is entered with. Only the size is declared.
class cMerceGarradorStateBaseNet : public MtObject {
    MT_CLASS(cMerceGarradorStateBaseNet)

    virtual void vf10(MtPropertyList* list);

    char unk04[0x20];
};

// What it is entered with after a critical hit. Only the size is declared.
class cMerceGarradorStateCriticalHitNet : public cMerceGarradorStateBaseNet {
    MT_CLASS(cMerceGarradorStateCriticalHitNet)

    virtual void vf10(MtPropertyList* list);

    char unk24[4];
};

} // namespace mercs

#endif
