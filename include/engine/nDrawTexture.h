#ifndef ENGINE_N_DRAW_TEXTURE_H
#define ENGINE_N_DRAW_TEXTURE_H

#include "engine/MtObject.h"

namespace nDraw {

// The bases of what is drawn with. Only what is used is declared.
class Resource : public MtObject {
    MT_CLASS(Resource)

    void FUN_006024dc(); // probably releases

    u8 unk04[0xc];
};

class Buffer : public Resource {
    MT_CLASS(Buffer)

    u8 unk10[0xc];
};

class Texture : public Buffer {
    MT_CLASS(Texture)

    Texture(u32 width, u32 height, u32 arg2, u32 format, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8,
            const void* data);

    u8 unk1C[0x64];
};

} // namespace nDraw

#endif
