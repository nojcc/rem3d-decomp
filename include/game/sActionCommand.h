#ifndef GAME_S_ACTION_COMMAND_H
#define GAME_S_ACTION_COMMAND_H

#include "engine/MtSingleton.h"

namespace mercs {

class cActionCommand;

// What offers the action commands. Only the members used are declared.
class sActionCommand : public MtSingleton<sActionCommand> {
    MT_CLASS(sActionCommand)

    cActionCommand* FUN_004a0698();             // probably the command that is up
    void FUN_004a0850(cActionCommand* command); // probably adds it
    void FUN_004a11e0(cActionCommand* command); // takes it out

    char unk18[0xf8];
};

} // namespace mercs

#endif
