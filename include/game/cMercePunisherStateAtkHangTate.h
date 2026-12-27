#ifndef GAME_C_MERCE_PUNISHER_STATE_ATK_HANG_TATE_H
#define GAME_C_MERCE_PUNISHER_STATE_ATK_HANG_TATE_H

#include "game/cMerceBuiKichwaState.h"

namespace mercs {

class uMerceEnemy;
class cMercePunisherStateAtkHangTate;

class cMercePunisherState : public cMerceState {
    MT_CLASS(cMercePunisherState)

    void FUN_0051d1b0(uMerceEnemy* enemy, f32* out);

    char unk0D[0x1b];
};

class cMercePunisherStateAtkHangTate : public cMercePunisherState {
    MT_CLASS(cMercePunisherStateAtkHangTate)

    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);

    u8 unk28;
    u8 unk29;
    u8 unk2A;
    f32 unk2C;
    u8 unk30;
    char unk31[7];
};

// The class of the object an enemy holds at 0x1384, named after the function used.
class Unk00583a80 {
  public:
    void FUN_00583a80(cMercePunisherStateAtkHangTate* state);
};

} // namespace mercs

#endif
