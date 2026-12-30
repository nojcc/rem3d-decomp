#ifndef GAME_C_DYING_CONTROL_H
#define GAME_C_DYING_CONTROL_H

#include "engine/MtObject.h"

namespace mercs {

// Probably what runs while a player is dying. Only what is used is declared.
class cDyingControl : public MtObject {
    MT_CLASS(cDyingControl)

    cDyingControl();
    void FUN_00503b58(); // probably ends its signs

    char unk04[0x38];
};

} // namespace mercs

#endif
