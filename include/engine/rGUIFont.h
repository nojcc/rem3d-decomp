#ifndef ENGINE_R_GUI_FONT_H
#define ENGINE_R_GUI_FONT_H

#include "engine/cResource.h"

// The font a GUI writes with. Only what is used is declared; the name of the member is ours.
class rGUIFont : public cResource {
    MT_CLASS(rGUIFont)

    char unk60[0x18];
    u32 unk78_0 : 8;
    u32 mSize : 16; // probably the size of the font in pixels
    u32 unk78_24 : 8;
    char unk7C[4];
};

#endif
