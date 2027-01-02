#ifndef GAME_U_MERCE_PUNISHER_H
#define GAME_U_MERCE_PUNISHER_H

#include "game/cMercePunisherStateNet.h"
#include "game/cSwitchParts.h"
#include "game/uMerceEnemy.h"

namespace mercs {

class uPlayer;

// Probably the parts of its motions, by attack number.
extern const u32 DAT_00814a7c[11];

class uMercePunisher : public uMerceEnemy {
    MT_CLASS(uMercePunisher)

    uMercePunisher() : unk1384(0), unk138C(0.0f) {
        FUN_004ef214(18000.0f);
        FUN_004ed208(mMaxVitality);
        unk119C = DAT_00814a7c;
        unk11A0 = 11;
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf78();
    virtual u32 vfB0() const;
    virtual bool vfD0(const Unk00498bf0& hit);
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value);
    virtual void vf114();

    void FUN_0050aa58();
    cMercePunisherStateBaseNet* FUN_0050ab8c(); // fills the one it keeps

    uPlayer* unk1384;
    char unk1388[4];
    f32 unk138C; // probably the direction it is to face when hit
    cSwitchParts unk1390;
    char unk13B8[4];
    cMercePunisherStateBaseNet unk13BC;
};

class uMercePunisherRed : public uMercePunisher {
    MT_CLASS(uMercePunisherRed)

    uMercePunisherRed() {
        unk13CC = 0.0f;
    }
    virtual Unk004e8b24List vf70() const;
    virtual void vf114();

    f32 unk13CC;
};

} // namespace mercs

#endif
