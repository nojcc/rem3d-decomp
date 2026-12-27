#ifndef GAME_C_MERCE_STATE_H
#define GAME_C_MERCE_STATE_H

#include "game/cCharaStateBase.h"

namespace mercs {

class cMerceState : public cCharaStateBase {
    MT_CLASS(cMerceState)

    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
};

} // namespace mercs

#endif
