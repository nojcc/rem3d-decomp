#ifndef GAME_C_MERCE_BUI_KICHWA_STATE_H
#define GAME_C_MERCE_BUI_KICHWA_STATE_H

#include "game/cCharaStateBase.h"

namespace mercs {

class cMerceState : public cCharaStateBase {
    MT_CLASS(cMerceState)
};

class cMerceBuiKichwaState : public cMerceState {
    MT_CLASS(cMerceBuiKichwaState)

    virtual ~cMerceBuiKichwaState();

    char unk10[0x10];
};

class cMerceBuiKichwaStateAtkCatch : public cMerceBuiKichwaState {
    MT_CLASS(cMerceBuiKichwaStateAtkCatch)

    virtual ~cMerceBuiKichwaStateAtkCatch();

    char unk20[8];
};

} // namespace mercs

#endif
