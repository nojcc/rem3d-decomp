#ifndef GAME_U_MERCE_PUNISHER_H
#define GAME_U_MERCE_PUNISHER_H

#include "game/uMerceEnemy.h"

namespace mercs {

class Unk00583a80;

// What the function at 0x50ab8c fills in and returns: probably the enemy's state for the other players. Only the member
// used is declared; the name is ours.
struct Unk0050ab8c {
    char unk00[0xC];
    u8 unk0C; // probably whether the way is used
};

class uMercePunisher : public uMerceEnemy {
    MT_CLASS(uMercePunisher)

    virtual void vf78();
    virtual bool vfD0(const Unk00498bf0& hit);
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value);
    virtual void vf114();

    void FUN_0050aa58();

    Unk00583a80* unk1384;
    char unk1388[0x48];
};

} // namespace mercs

#endif
