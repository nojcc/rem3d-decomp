#ifndef GAME_C_MERCE_POPOKARIMU_STATE_NET_H
#define GAME_C_MERCE_POPOKARIMU_STATE_NET_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"

namespace mercs {

// What a state of the Popokarimu is entered with.
class cMercePopokarimuStateNet : public MtObject {
    MT_CLASS(cMercePopokarimuStateNet)

    virtual void vf10(MtPropertyList* list);

    MtVector3 unk08; // probably where the enemy is
    f32 unk18;       // probably the direction it faces
    bool unk1C;
};

} // namespace mercs

#endif
