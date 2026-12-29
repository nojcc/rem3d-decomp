#ifndef GAME_U_MERCE_CHAIN_SAW_H
#define GAME_U_MERCE_CHAIN_SAW_H

#include "game/cNeckControl.h"
#include "game/cSwitchParts.h"
#include "game/uMerceEnemy.h"

namespace mercs {

class uMerceChainSaw : public uMerceEnemy {
    MT_CLASS(uMerceChainSaw)

    virtual u32 vf114();
    virtual u32 vf118();
    virtual u32 vf11C();

    f32 unk1384; // probably how long it plays dead
    s16 unk1388;
    bool unk138A;
    u8 unk138B;
    u8 unk138C;
    u8 unk138D;
    u8 unk138E;
    u8 unk138F;
    u32 unk1390; // probably a chance in percent
    u8 unk1394;  // Probably a flag of the attack being made
    char unk1395[3];
    UnkValue unk1398; // probably a time in seconds
    f32 unk139C;      // probably three values unk1398 is set from, by the kind of action
    f32 unk13A0;
    f32 unk13A4;
    f32 unk13A8;
    f32 unk13AC;
    u8 unk13B0;
    u8 unk13B1;
    cSwitchParts unk13B4;
    cNeckControl unk13E0;
    u32 unk14D8;
    cCharaEffect::Handle unk14DC;
};

} // namespace mercs

#endif
