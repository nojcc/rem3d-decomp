#ifndef GAME_U_GUI_MAIN_MENU_MAIN_H
#define GAME_U_GUI_MAIN_MENU_MAIN_H

#include "engine/MtSingleton.h"
#include "game/uBioGUI.h"

namespace mercs {

// What it is is not known.
struct Unk004ca250 {
    void FUN_004ca250();
};

// The frame of the main menu, with the parts that its screens share.
class uGUI_MainMenuMain : public uBioGUI {
    MT_CLASS(uGUI_MainMenuMain)
    MT_PLAIN_SINGLETON(uGUI_MainMenuMain)

    void FUN_004c8898(s32 arg);
    void FUN_004c88d4(s32 arg0, s32 arg1);
    s32 FUN_004c8a48();                              // unk17C as 0, 1 or 2
    void FUN_004c8ce4(s32 arg0, s32 arg1, s32 arg2); // probably shows a skill's figures
    void FUN_004c8f68(u32 no, s32 base, s32 offset);
    void FUN_004c8fa0(u32 no, const char* text);
    void FUN_004c9080(u32 no, const char* text, const char* other);
    void FUN_004c9160(s32 value); // sets the variable 50
    void FUN_004c9204();
    void FUN_004c92b0();
    void FUN_004c932c(s32 no);
    void FUN_004c937c(s32 no);
    void FUN_004c9510(s32 chara, s8 costume, s8 open); // shows a character
    void FUN_004c9554(const char* text);
    void FUN_004c958c(s32 chara, s8 costume);
    void FUN_004c9714();
    void FUN_004c9730();
    void FUN_004c99e4(s32 value);
    void FUN_004c99fc(s32 value);

    // Takes unk18A, so that it is answered once. The name is ours.
    s8 takeUnk18A() {
        s8 value = unk18A;
        unk18A = 0;
        return value;
    }

    char unk178[4];
    u32 unk17C;
    char unk180[0xa];
    s8 unk18A; // probably set to leave the screen that is shown
    u8 unk18B;
    char unk18C[0xb8];
    Unk004ca250* unk244;
};

} // namespace mercs

#endif
