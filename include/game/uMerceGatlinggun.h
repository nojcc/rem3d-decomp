#ifndef GAME_U_MERCE_GATLINGGUN_H
#define GAME_U_MERCE_GATLINGGUN_H

#include "game/uMerceEnemy.h"

namespace mercs {

// Probably the squared distances at which its damage from a hit falls.
extern const f32 DAT_00814820[3];

class uMerceGatlinggun : public uMerceEnemy {
    MT_CLASS(uMerceGatlinggun)

    uMerceGatlinggun();
    virtual ~uMerceGatlinggun();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf88();
    virtual void vf90();
    virtual bool vfD0(const Unk00498bf0& hit);
    virtual void vfD4(const Unk00498bf0& hit);
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value);

    // Whether attack 10 does it no harm: it does with none of these flags. The name is ours.
    static bool isIgnored(const Unk00498bf0& hit) {
        return hit.unk44 == 10 && !(hit.unk58 & 0x202780);
    }

    char unk1384[0x148];
    u8 unk14CC;
    char unk14CD[3];
    u32 unk14D0; // probably how it was last hit, sent with the next two
    u32 unk14D4; // probably the players who have to be told, one bit each
    u32 unk14D8;
    char unk14DC[4];
    bool unk14E0;
    char unk14E1[0x17];
};

} // namespace mercs

#endif
