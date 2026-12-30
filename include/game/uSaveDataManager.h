#ifndef GAME_U_SAVE_DATA_MANAGER_H
#define GAME_U_SAVE_DATA_MANAGER_H

#include "engine/cUnit.h"

namespace mercs {

// The unit that saves the game.
class uSaveDataManager : public cUnit {
    MT_CLASS(uSaveDataManager)

    uSaveDataManager();
    void FUN_004e854c(s32 arg); // probably starts saving

    char unk30[0x10e];
    u8 unk13E; // probably the step it is in; 7 when it is done
    char unk13F[0x20d9];
};

} // namespace mercs

#endif
