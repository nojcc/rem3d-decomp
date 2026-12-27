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
    };

    f32 mBaseFps; // the name is after the unit's property
    Header* mpData;
    char unk68[0x30];
};

#endif
