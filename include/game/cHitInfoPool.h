#ifndef GAME_C_HIT_INFO_POOL_H
#define GAME_C_HIT_INFO_POOL_H

#include "engine/MtObject.h"

namespace mercs {

// Nothing of it is declared yet but its registered size, 0x1c.
class cHitInfoPool : public MtObject {
    MT_CLASS(cHitInfoPool)

    virtual ~cHitInfoPool();
    void FUN_00498db0();

    u8 unk04[0x18];
};

} // namespace mercs

#endif
