#ifndef GAME_U_GUI_STAFF_ROLL_H
#define GAME_U_GUI_STAFF_ROLL_H

#include "engine/MtColor.h"
#include "game/uBioGUI.h"

namespace mercs {

extern const MtColor DAT_009b6494; // the colour the screen is covered with

// The staff roll. Only its draw function is declared.
class uGUI_StaffRoll : public uBioGUI {
    MT_CLASS(uGUI_StaffRoll)

    virtual ~uGUI_StaffRoll();
    virtual void vf2C(cDraw* context);

    char unk178[0x798];
};

} // namespace mercs

#endif
