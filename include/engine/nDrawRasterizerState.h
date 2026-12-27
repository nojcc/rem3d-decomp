#ifndef ENGINE_N_DRAW_RASTERIZER_STATE_H
#define ENGINE_N_DRAW_RASTERIZER_STATE_H

#include "engine/nDrawResource.h"

namespace nDraw {

// Only what is used is declared.
class RasterizerState : public Resource {
    MT_CLASS(RasterizerState)

    // What a state is made from; the names of the fields are ours.
    struct Desc {
        u32 unk00_0 : 24;
        u32 unk00_24 : 3;
        u32 unk00_27 : 5;
        u32 unk04[3];
        u32 unk10;
        u32 unk14;
        f32 unk18;
        f32 unk1C;
        f32 unk20;
    };

    RasterizerState(const Desc& desc);

    u8 unk10[0x64];
};

} // namespace nDraw

#endif
