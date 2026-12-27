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
        u32 unk1C : 16;
        u32 drawView : 16;
    };

    f32 mBaseFps; // the name is after the unit's property
    Header* mpData;
    char unk68[0x30];
};

#endif
