#ifndef GAME_C_ACTION_COMMAND_H
#define GAME_C_ACTION_COMMAND_H

#include "game/uActionIcon.h"

namespace mercs {

// Only the members used are declared; the setter's name is ours.
class cActionCommand : public MtObject {
    MT_CLASS(cActionCommand)

    void FUN_0049bebc();

    void setUnk0C(u16 value) { // the name is ours
        unk0C = value;
    }

    char unk04[8];
    u16 unk0C;
    char unk0E[0x7e];
    uActionIcon* unk8C;
    char unk90[0x14];
};

} // namespace mercs

#endif
