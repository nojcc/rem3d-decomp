#ifndef GAME_U_MERCE_CHAIN_SAW_H
#define GAME_U_MERCE_CHAIN_SAW_H

#include "game/uMerceEnemy.h"

namespace mercs {

class uMerceChainSaw : public uMerceEnemy {
    MT_CLASS(uMerceChainSaw)

    char unk1388[0x10];
    f32 unk1398; // probably a time in seconds
    char unk139C[0x14c];
};

} // namespace mercs

#endif
