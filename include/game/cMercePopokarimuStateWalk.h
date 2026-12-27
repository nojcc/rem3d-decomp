#ifndef GAME_C_MERCE_POPOKARIMU_STATE_WALK_H
#define GAME_C_MERCE_POPOKARIMU_STATE_WALK_H

#include "engine/MtVector.h"
#include "game/cMerceBuiKichwaState.h"

namespace mercs {

extern const f32 DAT_008ac6f0;

class cMercePopokarimuState : public cMerceState {
    MT_CLASS(cMercePopokarimuState)

    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);

    u8 unk0D; // the second point is given to the cloth
    MtVector3 unk10;
};

class cMercePopokarimuStateWalk : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateWalk)

    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
};

} // namespace mercs

#endif
