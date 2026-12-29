#ifndef ENGINE_S_GUI_H
#define ENGINE_S_GUI_H

#include "engine/MtSingleton.h"
#include "engine/cSystem.h"

class rGUIFont;
struct cGUITextNode;

// The system of the GUIs; the game creates the derived sBioGUI. Only what written code uses is declared, without
// the virtual functions; the names of the members are ours.
class sGUI : public cSystem {
    MT_CLASS(sGUI)
    MT_PLAIN_SINGLETON(sGUI)

    // Probably frees a list of the steps of a text.
    void FUN_004717f8(cGUITextNode** list);
    rGUIFont* FUN_00472344(u32 no); // one of the eight fonts

    char unk14[0xc];
    rGUIFont* mpFonts[8];
    char unk40[0x50];
};

#endif
