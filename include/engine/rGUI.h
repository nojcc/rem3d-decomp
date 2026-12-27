#ifndef ENGINE_R_GUI_H
#define ENGINE_R_GUI_H

#include "engine/MtRect.h"
#include "engine/cResource.h"

struct Unk006f0994;

// The tables of a GUI layout, as loaded. Only what is read is declared.
struct Unk00475c18 {
    char unk00[0x40];
    u32 unk40; // the number of steps at unkA8
    u32 unk44; // the number of entries uGUI keeps at unk114
    char unk48[0x30];
    u32 unk78; // the number of objects uGUI keeps at unk118
    char unk7C[0x14];
    Unk006f0994* unk90; // the step a layout starts with
    char unk94[0x14];
    Unk006f0994* unkA8;
};

// A GUI layout.
class rGUI : public cResource {
    MT_CLASS(rGUI)

    Unk00475c18* mpData;
    char unk64[0xc];
    MtSize unk70; // probably the size of the screen the layout was made for
    char unk78[0x8];
};

#endif
