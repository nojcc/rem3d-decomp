#ifndef GAME_U_MERCE_CHAIN_SAW_H
#define GAME_U_MERCE_CHAIN_SAW_H

#include "game/uMerceEnemy.h"

namespace mercs {

class uMerceChainSaw : public uMerceEnemy {
    MT_CLASS(uMerceChainSaw)

    virtual u32 vf114();
    virtual u32 vf118();
    virtual u32 vf11C();

    f32 unk1384; // probably how long it plays dead
    s16 unk1388;
    char unk138A;
    u8 unk138B;
    char unk138C;
    u8 unk138D;
    u8 unk138E;
    char unk138F[5];
    u8 unk1394; // Probably a flag of the attack being made
    char unk1395[3];
    UnkValue unk1398; // probably a time in seconds
    char unk139C[0xc];
    f32 unk13A8;
    char unk13AC[4];
    u8 unk13B0;
    u8 unk13B1;
    char unk13B2[0x136];
};

} // namespace mercs

#endif
