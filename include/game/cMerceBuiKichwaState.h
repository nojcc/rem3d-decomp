#ifndef GAME_C_MERCE_BUI_KICHWA_STATE_H
#define GAME_C_MERCE_BUI_KICHWA_STATE_H

#include "game/cMerceState.h"

namespace mercs {

class cMerceBuiKichwaState : public cMerceState {
    MT_CLASS(cMerceBuiKichwaState)

    char unk10[0x10];
};

class cMerceBuiKichwaStateAtkCatch : public cMerceBuiKichwaState {
    MT_CLASS(cMerceBuiKichwaStateAtkCatch)

    virtual ~cMerceBuiKichwaStateAtkCatch();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf28(uCharaBase* chara);

    char unk20[8];
};

} // namespace mercs

#endif
