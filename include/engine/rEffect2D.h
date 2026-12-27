#ifndef ENGINE_R_EFFECT_2D_H
#define ENGINE_R_EFFECT_2D_H

#include "engine/cResource.h"

// A flat effect's file.
class rEffect2D : public cResource {
    MT_CLASS(rEffect2D)

    // The start of the file's data. The names are ours.
    struct Header {
        u32 flags; // bit 17: the draw view is set from it
        u32 drawPriority;
        u32 unk08[5];
        u16 unk1C;
        u16 drawView;
        char unk20[0x10];
        f32 unk30; // where the fading in by distance starts and ends, then the fading out; probably
        f32 unk34;
        f32 unk38;
        f32 unk3C;
    };

    f32 mBaseFps; // the name is after the unit's property
    Header* mpData;
    char unk68[0x30];
};

#endif
