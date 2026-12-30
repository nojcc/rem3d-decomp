#ifndef GAME_S_BIO_GUI_H
#define GAME_S_BIO_GUI_H

#include "engine/MtSingleton.h"
#include "engine/rGUIMessage.h"
#include "engine/sGUI.h"

namespace mercs {

// Probably the console's play coins, which some things are bought with.
struct Unk004ae820 {
    s32 FUN_004ae820(u32 num); // probably spends them; -1 when there are too few, -2 when it fails

    u32 unk00; // probably how many there are
};

// The game's GUI system.
class sBioGUI : public sGUI {
    MT_CLASS(sBioGUI)
    MT_PLAIN_SINGLETON(sBioGUI)

    Unk004ae820 unk90;
    char unk94[8];
    rGUIMessage* unk9C; // the game's messages
    char unkA0[0x10];
};

} // namespace mercs

#endif
