#ifndef GAME_C_UPPER_WAIT_STATE_H
#define GAME_C_UPPER_WAIT_STATE_H

#include "game/cCharaStateBase.h"

namespace mercs {
namespace Upper {

// The state of a player's upper body that waits.
class WaitState : public cCharaStateBase {
    MT_CLASS(WaitState)

    virtual ~WaitState();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
};

} // namespace Upper
} // namespace mercs

#endif
