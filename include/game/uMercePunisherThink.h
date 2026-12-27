#ifndef GAME_U_MERCE_PUNISHER_THINK_H
#define GAME_U_MERCE_PUNISHER_THINK_H

#include "game/uMerceThink.h"

namespace mercs {

class uMerceEnemy;

class uMercePunisherThink : public uMerceThink {
    MT_CLASS(uMercePunisherThink)

    // Probably advances the timers and grades the enemy's vitality.
    void FUN_00524e68();

    uMerceEnemy* unk68;
    u32 unk6C;
    char unk70[0x24];
    f32 unk94; // probably the time attacks are held back
    u8 unk98;
    u8 unk99; // 0, 1 or 2 as the vitality falls
    char unk9A[6];
    f32 unkA0; // probably the time until the next path search
    char unkA4[4];
};

} // namespace mercs

#endif
