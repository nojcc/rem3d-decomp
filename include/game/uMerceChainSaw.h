#ifndef GAME_U_MERCE_CHAIN_SAW_H
#define GAME_U_MERCE_CHAIN_SAW_H

#include "game/uMerceEnemy.h"

namespace mercs {

class uMerceChainSaw : public uMerceEnemy {
    MT_CLASS(uMerceChainSaw)

    virtual u32 vf114();
    virtual u32 vf118();
    virtual u32 vf11C();

    char unk1388[0xc];
    u8 unk1394; // Probably a flag of the attack being made
    char unk1395[3];
    f32 unk1398; // probably a time in seconds
    char unk139C[0x14c];
};

} // namespace mercs

#endif
