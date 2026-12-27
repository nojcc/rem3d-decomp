#ifndef ENGINE_R_EFFECT_LIST_H
#define ENGINE_R_EFFECT_LIST_H

#include "engine/cResource.h"

// A list of effects, declared as far as its users need. The names of the members and of the structure are ours.
class rEffectList : public cResource {
    MT_CLASS(rEffectList)

    // The start of the file's data.
    struct Header {
        u32 unk00_0 : 1;
        u32 unk00_1 : 1;
        u32 unk00_2 : 30;
        u32 mDrawView : 10;
        u32 unk04_10 : 6;
        u32 mBoundaryType : 4;
        u32 unk04_20 : 4;
        u32 unk04_24 : 8;
    };

    const Header* getHeader() const {
        u32 offset = mDataOffset;
        return offset ? reinterpret_cast<const Header*>(mpBuffer + offset) : 0;
    }

    f32 mBaseFps; // probably
    u8* mpBuffer;
    char unk68[0x24];
    u32 mDataOffset;
};

#endif
