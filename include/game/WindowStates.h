#ifndef GAME_WINDOW_STATES_H
#define GAME_WINDOW_STATES_H

#include "game/EventStateBase.h"

namespace mercs {

// The player's states at the windows: of one source file, as their registrations show. The file's name is ours.

class PlayerJumpOut : public EventStateBase {
    MT_CLASS(PlayerJumpOut)

    PlayerJumpOut() : EventStateBase(10) {
    }
    virtual ~PlayerJumpOut();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf28(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class PlayerClimbOver : public EventStateBase {
    MT_CLASS(PlayerClimbOver)

    PlayerClimbOver() : EventStateBase(10) {
    }
    virtual ~PlayerClimbOver();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf28(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

} // namespace mercs

#endif
