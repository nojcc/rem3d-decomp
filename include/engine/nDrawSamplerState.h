#ifndef ENGINE_N_DRAW_SAMPLER_STATE_H
#define ENGINE_N_DRAW_SAMPLER_STATE_H

#include "engine/nDrawResource.h"

namespace nDraw {

// Only what is used is declared.
class SamplerState : public Resource {
    MT_CLASS(SamplerState)

    // What a state is made from; the names of the fields are ours.
    struct Desc {
        u32 unk00;
        u32 unk04[2];
        f32 unk0C;
        u32 unk10[4];
        f32 unk20;
        u32 unk24;
    };

    SamplerState(const Desc& desc);

    u8 unk10[0x58];
};

} // namespace nDraw

#endif
