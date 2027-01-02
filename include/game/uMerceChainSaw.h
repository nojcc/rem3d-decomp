#ifndef GAME_U_MERCE_CHAIN_SAW_H
#define GAME_U_MERCE_CHAIN_SAW_H

#include "engine/cAISvPathFinding.h"
#include "game/cNeckControl.h"
#include "game/cSwitchParts.h"
#include "game/uMerceEnemy.h"

namespace mercs {

// Probably the parts of its motions, by attack number.
extern const u32 DAT_0081456c[10];

class uMerceChainSaw : public uMerceEnemy {
    MT_CLASS(uMerceChainSaw)

    uMerceChainSaw();
    virtual ~uMerceChainSaw();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
    virtual void vf7C();
    virtual void vf8C();
    virtual u32 vfB0() const;
    virtual void vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect);
    virtual bool vfD0(const Unk00498bf0& hit);
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value);
    virtual void vfDC(u32 state, u32 arg1);
    virtual const u8* vf114();
    virtual const u8* vf118();
    virtual const u8* vf11C();
    // The original has zero in the slot of vf120: nothing is known of its body.
    virtual void vf120();
    // Probably whether a path may go from one node to the next; unkE88 is given it.
    bool FUN_00508140(cAISvPathFinding::Node* from, cAISvPathFinding::Node* to);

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

class uMerceChainSawRed : public uMerceChainSaw {
    MT_CLASS(uMerceChainSawRed)

    uMerceChainSawRed() {
    }
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
};

class uMerceBigChainSaw : public uMerceChainSaw {
    MT_CLASS(uMerceBigChainSaw)

    uMerceBigChainSaw() {
        unk13A8 = 1.25f;
    }
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
    virtual const u8* vf114();
    virtual const u8* vf118();
    virtual const u8* vf11C();
};

} // namespace mercs

#endif
