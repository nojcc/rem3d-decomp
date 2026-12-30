#ifndef GAME_C_FSM_ACTION_H
#define GAME_C_FSM_ACTION_H

#include "engine/MtDTI.h"

namespace mercs {

// The base of what a state machine drives. Only its registration is known.
class cFsmAction : public MtObject {
    MT_CLASS(cFsmAction)

    char unk04[0x94];
};

} // namespace mercs

#endif
