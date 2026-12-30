#ifndef ENGINE_R_EFFECT_ANIM_H
#define ENGINE_R_EFFECT_ANIM_H

#include "engine/MtRect.h"
#include "engine/cResource.h"
#include "engine/nPrim.h"

// The animations of an effect's pictures, declared as far as its users need. The names of the members and of the
// structure are ours.
class rEffectAnim : public cResource {
    MT_CLASS(rEffectAnim)

    // One animation.
    struct Sequence {
        u32 unk00; // the offset of its frames from mpSequence
        u32 unk04; // the number of frames
        char unk08[8];
        MtPoint unk10;
        u32 unk18_0 : 16;
        u32 unk18_16 : 16;
        u32 unk1C_0 : 16;
        u32 unk1C_16 : 16;
    };

    // One frame of an animation.
    struct Frame {
        nPrim::TexRect mRect; // the picture's place in the texture
        f32 unk08[4];         // probably the near and the far corner of its picture
    };

    // Animation number no. The name is ours.
    const Sequence* getSequence(u32 no) const {
        return mpSequence + no;
    }

    // Frame number no of an animation. The name is ours.
    const Frame* getFrame(u32 sequence, u32 no) const {
        const u8* frames = reinterpret_cast<const u8*>(mpSequence) + mpSequence[sequence].unk00;
        return reinterpret_cast<const Frame*>(frames) + no;
    }

    u32 unk60;
    u32 unk64;
    Sequence* mpSequence;
    u32 unk6C;
};

#endif
