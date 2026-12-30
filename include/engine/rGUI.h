#ifndef ENGINE_R_GUI_H
#define ENGINE_R_GUI_H

#include "engine/MtRect.h"
#include "engine/cResource.h"

class cGUIFontFilter;
class rGUIFont;
struct Unk00475c18;
struct Unk006f0994;

// A GUI layout. The names of the helper types and of their members are ours.
class rGUI : public cResource {
    MT_CLASS(rGUI)

    // An entry of the layout's table of fonts.
    struct Font {
        u32 unk00; // the number it is found by
        rGUIFont* mpFont;
        u32 unk08;
    };

    // An entry of the table of the layout's data at unkCC; 0x46f844 releases its resource.
    struct UnkCC {
        u32 unk00; // the number it is found by
        u32 unk04;
        u32 unk08;
        cResource* unk0C;
        u32 unk10;
    };

    UnkCC* FUN_006f0390(u32 no) const; // the entry of a number, else null

    // The font and the filter of a number, else null. rGUI's own virtual at 0x46f844 releases the fonts of the
    // table the first searches, and deletes the objects of the array the second searches.
    Font* FUN_006f0334(u32 no) const;
    cGUIFontFilter* FUN_006f03d0(u32 id) const;

    Unk00475c18* mpData;
    char unk64[0xc];
    MtSize unk70;                  // probably the size of the screen the layout was made for
    cGUIFontFilter** mpFontFilter; // probably the font filters
    char unk7C[0x4];
};

// The tables of a GUI layout, as loaded. Only what is read is declared. The names of the members are ours.
struct Unk00475c18 {
    char unk00[0x40];
    u32 unk40; // the number of steps at unkA8
    u32 unk44; // the number of entries uGUI keeps at unk114
    char unk48[0x1c];
    u32 unk64;      // the number of entries at unkCC
    u32 mFontNum;   // at unkD0
    u32 mFilterNum; // of rGUI::mpFontFilter
    char unk70[0x8];
    u32 unk78; // the number of objects uGUI keeps at unk118
    char unk7C[0x14];
    Unk006f0994* unk90; // the step a layout starts with
    char unk94[0x14];
    Unk006f0994* unkA8;
    char unkAC[0x20];
    rGUI::UnkCC* unkCC;
    rGUI::Font* mpFont;
};

#endif
