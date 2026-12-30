#ifndef GAME_U_MERCE_PUNISHER_H
#define GAME_U_MERCE_PUNISHER_H

#include "game/cMercePunisherStateNet.h"
#include "game/uMerceEnemy.h"

namespace mercs {

class uPlayer;

class uMercePunisher : public uMerceEnemy {
    MT_CLASS(uMercePunisher)

    virtual void vf78();
    virtual bool vfD0(const Unk00498bf0& hit);
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value);
    virtual void vf114();

    void FUN_0050aa58();
    cMercePunisherStateBaseNet* FUN_0050ab8c(); // fills the one it keeps

    uPlayer* unk1384;
    char unk1388[4];
    f32 unk138C; // probably the direction it is to face when hit
    char unk1390[0x2c];
    cMercePunisherStateBaseNet unk13BC;
    char unk13CC[4];
};

} // namespace mercs

#endif
