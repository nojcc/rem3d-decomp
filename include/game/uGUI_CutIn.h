#ifndef GAME_U_GUI_CUT_IN_H
#define GAME_U_GUI_CUT_IN_H

#include "engine/MtSingleton.h"
#include "game/uBioGUI.h"

namespace mercs {

// The game's cut-ins: the other screens ask it for a transition or a question and wait for it.
class uGUI_CutIn : public uBioGUI {
    MT_CLASS(uGUI_CutIn)
    MT_PLAIN_SINGLETON(uGUI_CutIn)

    virtual bool vfB0(); // probably whether it is done with what it was last asked

    void FUN_004ba9b8();                // probably closes the message
    void FUN_004baf48(u32 id);          // probably shows the message
    void FUN_004ba734(u32 id, u32 arg); // probably asks the question with the message
    bool FUN_006f5e40() const;
    bool FUN_006f5f34() const;

    char unk178[2];
    u8 unk17A;
    u8 unk17B;
    u32 unk17C; // probably the answer
    char unk180[0x38];
};

} // namespace mercs

#endif
