#ifndef GAME_U_MERCE_GARRADOR_H
#define GAME_U_MERCE_GARRADOR_H

#include "game/cMerceGarradorStateNet.h"
#include "game/uMerceEnemy.h"

namespace mercs {

// Probably the squared distances at which its damage from a hit falls.
extern const f32 DAT_0081470c[3];

class uMerceGarrador : public uMerceEnemy {
    MT_CLASS(uMerceGarrador)

    uMerceGarrador();
    virtual ~uMerceGarrador();
    virtual void vf10(MtPropertyList* list);
    virtual void vf78();
    virtual bool vfD0(const Unk00498bf0& hit);
    virtual void vfD4(const Unk00498bf0& hit);
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value);

    // Probably the sound of a hit on part 1. The name is ours.
    static const u32 SE_PART_1 = 45;

    s32 FUN_0050889c(MtVector3& pos);                          // probably the strength of the noise it hears, and where
    cMerceGarradorStateBaseNet* FUN_005095a4();                // probably fills the one it keeps
    void FUN_00509ac8(cMerceGarradorStateCriticalHitNet* net); // probably fills one

    char unk1384[0x128];
    cMerceGarradorStateBaseNet unk14AC;
};

} // namespace mercs

#endif
