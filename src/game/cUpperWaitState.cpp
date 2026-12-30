#include "game/cUpperWaitState.h"

#include "game/uPlayer.h"

namespace mercs {
namespace Upper {

void WaitState::vf18(uCharaBase* chara, u32 arg, const void* param) {
    static_cast<uPlayer*>(chara)->FUN_00583460(0x1000);
}

} // namespace Upper
} // namespace mercs
