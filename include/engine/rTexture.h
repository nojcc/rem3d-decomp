#ifndef ENGINE_R_TEXTURE_H
#define ENGINE_R_TEXTURE_H

#include "engine/cResource.h"

namespace nDraw {
class Texture;
}

class rTexture : public cResource {
    MT_CLASS(rTexture)

    char unk60[0x6c];
    nDraw::Texture* mpTexture;
    f32 unkD0; // one over the width of mpTexture, probably
    f32 unkD4; // one over its height, probably
    u32 unkD8;
    u32 unkDC;
    u32 unkE0;
    u32 unkE4;
    u8 unkE8;
};

#endif
