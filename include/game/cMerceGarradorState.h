#ifndef GAME_C_MERCE_GARRADOR_STATE_H
#define GAME_C_MERCE_GARRADOR_STATE_H

#include "engine/MtVector.h"
#include "game/cCharaStateBase.h"

namespace mercs {

class uMerceEnemy;

class cMerceGarradorState : public cCharaStateBase {
    MT_CLASS(cMerceGarradorState)

    virtual ~cMerceGarradorState();
    // Probably picks the point the enemy looks at, hands it to the enemy and returns it.
    MtVector3 FUN_0051cf98(uMerceEnemy* enemy);

    u32 unk10;
    bool unk14;
    MtVector3 unk18;
};

class cMerceGarradorStateRun : public cMerceGarradorState {
    MT_CLASS(cMerceGarradorStateRun)

    virtual ~cMerceGarradorStateRun();
    virtual void vf2C(uCharaBase* chara);
};

} // namespace mercs

#endif
