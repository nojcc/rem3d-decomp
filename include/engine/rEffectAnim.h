#ifndef ENGINE_R_EFFECT_ANIM_H
#define ENGINE_R_EFFECT_ANIM_H

#include "engine/cResource.h"

// The animations of an effect's pictures, declared as far as its users need. The names of the members and of the
// structure are ours.
class rEffectAnim : public cResource {
    MT_CLASS(rEffectAnim)

    // One animation.
    struct Sequence {
        u32 unk00; // the offset of its frames from mpSequence
        u32 unk04; // the number of frames
        char unk08[0x18];
    };

    // Animation number no. The name is ours.
    const Sequence* getSequence(u32 no) const {
        return mpSequence + no;
    }

    u32 unk60;
    u32 unk64;
    Sequence* mpSequence;
    u32 unk6C;
};

#endif
