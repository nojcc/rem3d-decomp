#ifndef GAME_U_MERCE_PUNISHER_H
#define GAME_U_MERCE_PUNISHER_H

#include "game/uMerceEnemy.h"

namespace mercs {

class Unk00583a80;

class uMercePunisher : public uMerceEnemy {
    MT_CLASS(uMercePunisher)

    virtual void vf78();
    virtual bool vfD0(const Unk00498bf0& hit);
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value);

    Unk00583a80* unk1384;
    char unk1388[0x48];
};

} // namespace mercs

#endif
